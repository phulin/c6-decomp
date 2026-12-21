"""Render a compact GNU objdump diff for the candidate placed at the XP2 RVA."""
from difflib import unified_diff
import json
import re
import subprocess
import tempfile


def instructions(code, base):
    with tempfile.NamedTemporaryFile() as binary:
        binary.write(code)
        binary.flush()
        text = subprocess.check_output(
            ["objdump", "-D", "-z", "-w", "-b", "binary", "-m", "i386:x86-64", "-Mintel",
             f"--adjust-vma={base}", binary.name], text=True)
    lines = []
    for row in text.splitlines():
        fields = row.split("\t", 2)
        if len(fields) != 3:
            continue
        pos = int(fields[0].strip().rstrip(":"), 16) - base
        asm = " ".join(fields[2].split())
        lines.append((pos, len(fields[1].split()), asm))
    if not lines:
        raise ValueError("objdump returned no instructions")
    return lines


def inline_frames(image, code, base):
    """Look up the original call chain at each instruction, deduplicating repeated frames."""
    addresses = "".join(f"{base + pos:#x}\n" for pos, _, _ in instructions(code, base))
    output = subprocess.check_output(["llvm-symbolizer-18", "--obj=" + str(image), "--inlines",
                                      "--basenames", "--output-style=JSON"], input=addresses, text=True)
    frames = {}
    for line in output.splitlines():
        row = json.loads(line)
        for frame in row["Symbol"][:-1]:
            name = frame["FunctionName"]
            frames.setdefault(name, dict(rva=row["Address"], function=name,
                                         file=frame["FileName"], line=frame["Line"]))
    return list(frames.values())


def listing(code, base, labels, unknown, rodata_text=None):
    lines = []
    for pos, size, asm in instructions(code, base):
        for i in range(pos, pos + size):
            if i in unknown:
                asm += "  [" + unknown[i] + "]"
                break
        else:
            dest = re.search(r"(?:^j\w+ |^call |# )0x([0-9a-f]+)$", asm)
            if dest:
                addr = int(dest[1], 16)
                if addr in labels:
                    asm += "  " + labels[addr]
                elif rodata_text and asm.startswith("lea ") and (text := rodata_text(addr)) is not None:
                    asm += "  " + json.dumps(text)
                elif base <= addr < base + len(code):
                    asm = asm[:dest.start(1)-2] + f"+0x{addr-base:x}"
        lines.append(asm)
    return lines


def difference(result, rva, labels, limit=48, rodata_text=None):
    old = listing(result.original, rva, labels, {}, rodata_text)
    new = listing(result.candidate, rva, labels, result.unresolved, rodata_text)
    delta = list(unified_diff(old, new, "XP2", "candidate", n=2, lineterm=""))
    if not delta:
        return "Instruction text agrees. Inspect differing encodings."
    if limit and len(delta) > limit:
        delta = delta[:limit] + [f"... {len(delta)-limit} lines omitted (--limit 0 for full diff)"]
    return subprocess.check_output(["c++filt"], input="\n".join(delta), text=True).rstrip()
