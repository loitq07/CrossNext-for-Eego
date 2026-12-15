"""Run with python host-tests/touch-zone/run.py."""
from pathlib import Path
import os
import shlex
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
with tempfile.TemporaryDirectory() as directory:
    out_dir = Path(directory)
    i18n_dir = out_dir / "i18n"
    i18n_dir.mkdir(parents=True, exist_ok=True)
    py = str(ROOT.parent / ".build-venv/Scripts/python.exe") if (ROOT.parent / ".build-venv/Scripts/python.exe").exists() else "python3"
    subprocess.run(
        [py, "scripts/gen_i18n.py", "lib/I18n/translations", str(i18n_dir), "--builtin-langs", "en,es"],
        cwd=ROOT,
        check=True,
        stdout=subprocess.DEVNULL,
        env={**os.environ, "PYTHONUTF8": "1", "PYTHONIOENCODING": "utf-8"},
    )
    exe = out_dir / ("touch-zone-test.exe" if os.name == "nt" else "touch-zone-test")
    cxx = os.environ.get("CXX")
    if cxx:
        cmd = shlex.split(cxx)
    elif (ROOT.parent / ".build-venv/Scripts/python-zig.exe").exists():
        cmd = [str(ROOT.parent / ".build-venv/Scripts/python-zig.exe"), "c++"]
    else:
        cmd = ["c++"]
    subprocess.run(
        [*cmd, "-std=c++20", "-Wall", "-Wextra", "-Werror", "-I.", "-I" + str(i18n_dir), "-Ilib/I18n",
         "host-tests/touch-zone/test.cpp", "-o", str(exe)],
        cwd=ROOT,
        check=True,
    )
    subprocess.run([str(exe)], cwd=ROOT, check=True)
