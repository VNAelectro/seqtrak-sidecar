# SPDX-License-Identifier: MPL-2.0
# fm1-base's register check, which its device build runs after compiling, without the chip's compiler. sh tests/run_tests.sh
import re, sys
from pathlib import Path
root = Path(__file__).resolve().parents[1]
src = (root / "base/tools/build.py").read_text()
rules = {n: re.search(rf"^{n} = (re\.compile\(.*?\))$(?=\n(?:\w|\n))", src, re.M | re.S) for n in ("MMIO_LIT", "MMIO_CAST", "MMIO_ASM")}
if not all(rules.values()):
    sys.exit("check_registers.py: the rules are not where they were in base/tools/build.py")
rules = {n: eval(m[1], {"re": re}) for n, m in rules.items()}
bad = 0
for f in sorted((root / "app").glob("*.[ch]")):
    text = re.sub(r"/\*.*?\*/", lambda m: "\n" * m[0].count("\n"), f.read_text(), flags=re.S)
    for no, line in enumerate(text.splitlines(), 1):
        for n, rx in rules.items():
            m = rx.search(re.sub(r"//.*", "", line))
            if m:
                print(f"{f.name}:{no}: {n} {m[0].strip()}")
                bad = 1
sys.exit(bad)
