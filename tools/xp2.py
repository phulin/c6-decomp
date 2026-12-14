"""Look up an XP2 RVA from any checkout and print its Intel listing."""
import argparse
import json
from pathlib import Path
import subprocess

from class_assembly import OUT, read_tsv
from inventory import MODULE, ROOT, require


def evidence():
    if (OUT / "assembly.json").is_file():
        return OUT
    # Linked worktrees can read the primary checkout's immutable XP2 artifacts.
    common = subprocess.check_output(
        ["git", "rev-parse", "--path-format=absolute", "--git-common-dir"], cwd=ROOT, text=True)
    return Path(common.strip()).parent / "target/classes"


def show(folder, addresses):
    meta = json.loads((folder / "assembly.json").read_text())
    require(meta["sha256"] == MODULE, "wrong XP2 assembly cache")
    selected = set(addresses)
    missing = selected - meta["index"].keys()
    require(not missing, f"no ELF function at {sorted(missing)}")
    homes = {}
    report = ROOT / "target/graph/classification.tsv"
    if report.exists():
        homes = {r["rva"]: r for r in read_tsv(report) if r["rva"] in selected}
    symbols = {}
    for r in read_tsv(folder.parent / "graph/symbols.tsv"):
        if r["rva"] in selected:
            symbols.setdefault(r["rva"], []).append(r["symbol"])
    with (folder / "assembly.txt").open("rb") as listing:
        for a in addresses:
            print(f"// {a}  " + " | ".join(symbols[a]))
            if a in homes:
                h = homes[a]
                print("//", h["status"], "-", h["reason"])
                if h["parent_rva"]:
                    print("// Reconstruct with enclosing function", h["parent_rva"], h["location"])
                else:
                    print("// Indexed locations", h["declaration"], h["location"], h["test"])
            pos, size = meta["index"][a]
            listing.seek(pos)
            body = listing.read(size).decode()
            require(body.startswith(f"    {a}:"), f"incorrect cached listing for {a}")
            print("/*")
            print(body.replace("*/", "* /").replace("/*", "/ *"), end="")
            print("*/")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("rvas", nargs="+", type=lambda a: hex(int(a, 16)))
    args = parser.parse_args()
    show(evidence(), args.rvas)
