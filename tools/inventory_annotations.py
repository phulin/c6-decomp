"""Refresh the address-only index of research notes on a private project copy."""
import json
import shutil
import tempfile
from pathlib import Path

import pyghidra

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "target/inventory"
SOURCE = ROOT.parent / "c6-ghidra/projects"
OUT.mkdir(parents=True, exist_ok=True)

with tempfile.TemporaryDirectory(dir=OUT) as tmp:
    shutil.copyfile(SOURCE / "c6-linux.gpr", Path(tmp) / "c6-linux.gpr")
    shutil.copytree(SOURCE / "c6-linux.rep", Path(tmp) / "c6-linux.rep")
    pyghidra.start()
    from ghidra.base.project import GhidraProject
    from ghidra.program.model.listing import CommentType

    project = GhidraProject.openProject(tmp, "c6-linux", False)
    try:
        program = project.openProgram("/", "libGameCore_XP2.so-614d46", False)
        if program.getImageBase().getOffset() != 0:
            raise ValueError("unexpected XP2 image base")
        listing = program.getListing()
        it = listing.getCommentAddressIterator(program.getMemory(), True)
        entries = []
        while it.hasNext():
            addr = it.next()
            if not program.getMemory().getBlock(addr).isExecute():
                continue
            # Skip auto-imported C++ symbol labels, short import and section names.
            notes = (str(listing.getComment(t, addr) or "") for t in CommentType.values())
            if any(len(n) > 70 and not n.startswith("_Z") for n in notes):
                entries.append(addr.getOffset())
        result = dict(sha256=str(program.getExecutableSHA256()).lower(), entries=sorted(set(entries)))
        (OUT / "annotations.json").write_text(json.dumps(result))
        project.close(program)
    finally:
        project.close()
