"""Suorita komennolla make test. Syötteet luodaan tilapäishakemistoon."""
from pathlib import Path
import struct
import subprocess
import tempfile

juuri = Path(__file__).resolve().parent
testattu = 0


def tarkista(komento, tulos, koodi=0, syote=b""):
    global testattu
    ohjelma, *argumentit = komento
    ajo = subprocess.run([juuri / ohjelma, *argumentit], cwd=kansio,
                         input=syote, capture_output=True)
    if ajo.returncode != koodi or ajo.stdout != tulos:
        raise AssertionError((komento, ajo.returncode, ajo.stdout[:80], ajo.stderr))
    testattu += 1


with tempfile.TemporaryDirectory() as hakemisto:
    kansio = Path(hakemisto)
    a = b"Foo\nbarfoo\n" + b"x" * 100000 + b"foo"
    b = b"foo\n"
    data = bytes(range(256)) * 10
    for nimi, sisalto in [("a", a), ("b", b), ("tyhja", b""), ("data", data),
                          ("c", b"aaa"), ("d", b"aabb")]:
        (kansio / nimi).write_bytes(sisalto)

    tarkista(["my-cat"], b"", syote=b"ei tulosteta")
    tarkista(["my-cat", "a", "tyhja", "b", "data"], a + b + data)
    tarkista(["my-cat", "b", "puuttuu", "a"], b + b"my-cat: cannot open file\n", 1)
    tarkista(["my-grep"], b"my-grep: searchterm [file ...]\n", 1)
    tarkista(["my-grep", "foo", "a", "b"], a[4:] + b)
    tarkista(["my-grep", "foo"], a[4:], syote=a)
    tarkista(["my-grep", "", "a"], a)
    tarkista(["my-grep", "xyz", "a"], b"")
    tarkista(["my-grep", "foo", "b", "puuttuu"], b + b"my-grep: cannot open file\n", 1)
    for nimi in ("my-zip", "my-unzip"):
        tarkista([nimi], f"{nimi}: file1 [file2 ...]\n".encode(), 1)
        tarkista([nimi, "tyhja"], b"")
        tarkista([nimi, "puuttuu"], b"", 1)

    sarjat = struct.pack("=icic", 5, b"a", 2, b"b")
    tarkista(["my-zip", "c", "tyhja", "d"], sarjat)
    (kansio / "sarjat").write_bytes(sarjat)
    tarkista(["my-unzip", "sarjat", "sarjat"], b"aaaaabb" * 2)
    for virhe in (sarjat[:3], sarjat[:4], bytes(5)):
        (kansio / "rikki").write_bytes(virhe)
        tarkista(["my-unzip", "rikki"], b"", 1)

    pakattu = subprocess.check_output([juuri / "my-zip", "a", "data"], cwd=kansio)
    (kansio / "pakattu").write_bytes(pakattu)
    tarkista(["my-unzip", "pakattu"], a + data)

print(f"{testattu} testiä läpäisty.")
