"""Paikalliset testit LUT:n Unix Shell -tehtävänannosta. Apuna OpenAI Codex."""
import os
from pathlib import Path
import subprocess
import tempfile
import unittest

WISH = Path(os.environ.get("TEST_WISH", "./wish")).resolve()


class TestWish(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)

    def check_run(self, commands="", out="", err="", status=0, args=None, standard=False):
        if args is None:
            (self.root / "batch").write_text(commands)
            args = ["batch"]
            commands = ""
        env = os.environ.copy()
        env.pop("WISH_STANDARD_ERRORS", None)
        if standard:
            env["WISH_STANDARD_ERRORS"] = "1"
        p = subprocess.run([WISH, *args], input=commands, capture_output=True,
                           cwd=self.root, env=env, text=True, timeout=8)
        self.assertEqual((p.returncode, p.stdout, p.stderr), (status, out, err))

    def test_interactive(self):
        self.check_run("echo moi\nexit\necho ei\n", "wish> moi\nwish> ", args=[])

    def test_eof(self):
        self.check_run("", "wish> ", args=[])
        self.check_run("echo loppu", "loppu\n")

    def test_arguments(self):
        self.check_run("\n  \t\n\techo  yksi\tkaksi kolme  \r\n", "yksi kaksi kolme\n")

    def test_long_line(self):
        self.check_run("echo " + "x " * 5000, "x " * 4999 + "x\n")

    def test_exit(self):
        self.check_run("exit 1\necho ok\nexit\necho ei", "ok\n", "exit: expected no arguments\n")

    def test_cd(self):
        (self.root / "ala").mkdir()
        self.check_run("cd ala\necho ok>tulos\ncd ..\ncat ala/tulos", "ok\n")

    def test_bad_cd(self):
        self.check_run("cd\ncd a b\ncd puuttuu\necho ok", "ok\n",
                       "cd: expected one argument\n" * 2 + "cd: cannot change directory\n")

    def test_path(self):
        self.check_run("path\necho ei\npath /puuttuu /bin\necho ok", "ok\n", "Command not found\n")

    def test_path_order(self):
        for name in ("a", "b"):
            (self.root / name).mkdir()
            exe = self.root / name / "oma"
            exe.write_text("#!/bin/sh\necho " + name + "\n")
            exe.chmod(0o700)
        self.check_run("path b a\noma\npath a b\noma\npath /bin\noma", "b\na\n", "Command not found\n")

    def test_redirect(self):
        self.check_run("echo pitka > x\necho y>x\ncat x", "y\n")

    def test_both_streams(self):
        (self.root / "data").write_text("sisalto\n")
        self.check_run("cat data puuttuu>tulos")
        result = (self.root / "tulos").read_text()
        self.assertIn("sisalto", result)
        self.assertIn("puuttuu", result)

    def test_syntax(self):
        self.check_run("echo a >\necho b >>x\necho c > x y\necho d>x>y\n>x\necho ok", "ok\n",
                       "Invalid redirection\n" * 4 + "Missing command\n")
        self.assertFalse((self.root / "x").exists())

    def test_open_error(self):
        self.check_run("echo x>.\necho ok", "ok\n", "Cannot open output file\n")

    def test_parallel(self):
        # Ensimmäinen prosessi saa datan vasta, kun toinen avaa putken.
        os.mkfifo(self.root / "putki")
        self.check_run("cat putki>a&echo rinnakkain>putki & echo b>b\ncat a b", "rinnakkain\nb\n")

    def test_empty_parts(self):
        self.check_run("&\n & echo moi&& ", "moi\n")

    def test_missing(self):
        self.check_run("ei_tallaista\necho ok", "ok\n", "Command not found\n")

    def test_batch_errors(self):
        self.check_run(args=["puuttuu"], err="Cannot open batch file\n", status=1)
        self.check_run(args=["a", "b"], err="Usage: wish [batch_file]\n", status=1)

    def test_standard(self):
        self.check_run("cd\nei_tallaista\nexit x", err="An error has occurred\n" * 3, standard=True)


if __name__ == "__main__":
    unittest.main()
