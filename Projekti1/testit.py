"""Reverse-ohjelman testit. Testien laadinnassa käytettiin OpenAI Codexia."""
from pathlib import Path
import subprocess
import tempfile

reverse = Path(__file__).resolve().with_name("reverse")


def test(args="", data=b"", out=b"", err=b""):
    p = subprocess.run([reverse, *args.split()], input=data, capture_output=True,
                       cwd=directory, timeout=10)
    if (p.returncode, p.stdout, p.stderr) != (int(bool(err)), out, err):
        raise AssertionError((args, p.returncode, p.stdout[:80], p.stderr))


with tempfile.TemporaryDirectory() as directory:
    a = Path(directory) / "rivit.txt"
    a.write_bytes(b'eka\ntoka\nkolmas\n')
    b=b'kolmas\ntoka\neka\n'
    test('rivit.txt',out=b)
    test('rivit.txt tulos.txt')
    assert (Path(directory) / 'tulos.txt').read_bytes()==b
    test(data=a.read_bytes(),out=b)
    test()
    test(data=b'a\n\nb',out=b'b\n\na\n')
    test(data=b'a'*150000+b'\nb',out=b'b\n'+b'a'*150000+b'\n')
    test(data=b'x\n'*100000+b'y',out=b'y\n'+b'x\n'*100000)
    test('rivit.txt ./rivit.txt',err=b'Input and output file must differ\n')
    assert a.read_bytes()==b'eka\ntoka\nkolmas\n'
    test('puuttuu',err=b"error: cannot open file 'puuttuu'\n")
    test('rivit.txt .',err=b"error: cannot open file '.'\n")
    test('a b c',err=b'usage: reverse <input> <output>\n')
print("11 testiä läpäisty.")
