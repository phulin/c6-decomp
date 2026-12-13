"""Run from the repository root with gdb -nx -batch -x tools/trace_effects.py."""
import csv
import hashlib
import os
from pathlib import Path
import subprocess
import time

import gdb


ROOT = Path.cwd()
ARENA = ROOT.parent / "c6-native-arena"
CORE = ROOT.parent / "c6-assets-linux/libGameCore_XP2.so"
OUT = ARENA / "artifacts" / os.environ["XP2_TRACE_NAME"]
if OUT.parent != ARENA / "artifacts" or OUT.exists():
    raise ValueError("choose a new arena artifact name")
with CORE.open("rb") as binary:
    if hashlib.file_digest(binary, "sha256").hexdigest() != "a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa":
        raise ValueError("unexpected XP2 image")


def stopped_host(pid):
    try:
        proc = Path(f"/proc/{pid}")
        if (proc / "status").read_text().split("State:")[1].strip().startswith("T"):
            for row in (proc / "maps").read_text().splitlines():
                fields = row.split()
                if len(fields) == 6 and int(fields[2], 16) == 0 and fields[5].endswith(CORE.name):
                    if Path(fields[5]).samefile(CORE):
                        return pid, int(fields[0].split("-")[0], 16)
        for child in (proc / f"task/{pid}/children").read_text().split():
            if result := stopped_host(int(child)):
                return result
    except (ProcessLookupError, FileNotFoundError):
        pass


def pointer(addr):
    return int.from_bytes(gdb.selected_inferior().read_memory(addr, 8), "little")


# ApplyEffect saves the method pointer across intervening calls. At dispatch
# rdi holds the subject (r13 call) or effect (r12 calls).
SAVED = {0x23348ee: ("r13", 0x70), 0x23349a5: ("r12", 0x28), 0x2334a2b: ("r12", 0x28),
         0x235eb6c: ("rcx", 0x68), 0x2370dec: ("rcx", 0x68), 0x2371c0c: ("rcx", 0x68)}
MEMORY = {0x2332194, 0x2332213, 0x23322d7, 0x23322e8, 0x2332348, 0x23323b7,
          0x2333bdd, 0x2333f3f, 0x2333f95, 0x2334b6a, 0x2334b8f, 0x2336cfd,
          0x23271b2, 0x2337886, 0x2337916, 0x2337ba6, 0x2337c36}


class Site(gdb.Breakpoint):
    def __init__(self, pc, slot=None):
        super().__init__(f"*{base + pc:#x}", internal=True)
        self.pc = pc
        self.slot = slot

    def stop(self):
        frame = gdb.newest_frame()
        reg = lambda name: int(frame.read_register(name))
        if self.slot is None:
            writer.writerow(("entry", hex(self.pc), "", "", ""))
        else:
            if self.pc in SAVED:
                ap = pointer(reg("rdi"))
                target = reg(SAVED[self.pc][0])
                if target != pointer(ap + self.slot):
                    raise RuntimeError("saved target disagrees with live receiver")
            else:
                ap = reg("rax")
                target = pointer(ap + self.slot)
            writer.writerow(("call", hex(self.pc), hex(ap-base), hex(self.slot), hex(target-base)))
        return False


cmd = ["python3", "tools/benchmark.py", "--rounds", os.getenv("XP2_ROUNDS", "50"),
       "--policy-seed", os.getenv("XP2_SEED", "23"),
       "--profile", "timing", "--output", str(OUT)]
if era := os.environ.get("XP2_ERA"):
    cmd.extend(["--start-era", era, "--cache-profile", "native", "--cpus", "1"])
run = subprocess.Popen(cmd, cwd=ARENA, env=dict(os.environ, C6_ARENA_RECORDER_ATTACH="1"))
deadline = time.monotonic() + 600
while not (host := stopped_host(run.pid)):
    if run.poll() is not None or time.monotonic() > deadline:
        raise RuntimeError("arena did not reach recorder rendezvous")
    time.sleep(0.5)
pid, base = host
for setting in ["set auto-solib-add off", "set debuginfod enabled off", "set print thread-events off",
                "handle SIGSTOP nostop noprint nopass", "handle SIGPIPE nostop noprint pass",
                "handle SIGALRM nostop noprint pass", f"attach {pid}"]:
    gdb.execute(setting)
with (OUT / "effects.tsv").open("x", buffering=1) as log:
    writer = csv.writer(log, delimiter="\t", lineterminator="\n")
    writer.writerow(("kind", "site", "address_point", "slot", "target"))
    with open("target/graph/indirect.tsv") as f:
        for row in csv.DictReader(f, delimiter="\t"):
            pc = int(row["site"], 16)
            if pc in MEMORY:
                slot = int(row["displacement"], 16)
                assert row["operand"] == f"*{slot:#x}(%rax)"
                Site(pc, slot)
            elif pc in SAVED:
                assert row["operand"] == "*%" + SAVED[pc][0]
                Site(pc, SAVED[pc][1])
    with open("target/graph/symbols.tsv") as f:
        for row in csv.DictReader(f, delimiter="\t"):
            name = row["symbol"]
            if (row["rva"] in {"0x233fd50", "0x233fe40", "0x2340930", "0x2340a40", "0x2340be0",
                               "0x2342c70", "0x2342d90", "0x2342f30", "0x28c6a40", "0x29b1f60"} or
                name.startswith("GameEffects::GameEventHandler::On") or
                (name.startswith("GameEffects::Requirements::") and "::OnBuilding" in name)):
                Site(int(row["rva"], 16))
    gdb.execute("continue")
if run.wait(timeout=600):
    raise RuntimeError("arena failed")
print("Completed", OUT)
