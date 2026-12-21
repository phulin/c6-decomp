"""Replace simulator dependencies in compatible, addressed XP2 method bodies."""
import argparse
from collections import Counter, defaultdict
import csv
import io
import json
from pathlib import Path
import re
import subprocess
import sys

from check import ROOT, update
from generate import Spellings
from migrate import BASE, TAG, contents, emit, linkage_at, method_definition, publish, reserved
from port import Native, Skip, require, rows
import transform_ai
import transform_game
import transform_history
import transform_objects
import transform_requirements

RULES = (transform_ai.transform, transform_game.transform, transform_history.transform,
         transform_objects.transform, transform_requirements.transform)


def source_body(row, source):
    """Require the tagged AST definition to still occupy its original byte range."""
    a, = row["ast"]
    begin, start, end = a["start_byte"], a["body_start_byte"], a["body_end_byte"]
    require(start and 0 <= begin < start < end == a["end_byte"] <= len(source), "source-range")
    markers = TAG.findall(source[max(0, begin-320):begin].decode(errors="replace"))
    require(markers and markers[-1] == row["rva"] and a["rva"] == int(row["rva"], 16),
            "source-address")
    body = source[start:end].decode()
    require(body.startswith("{") and body.endswith("}"), "source-body")
    require(not TAG.search(body), "nested-address")
    return body


def apply(row, body, code, rules=RULES):
    proposals = [p for rule in rules if (p := rule(row, body, code)) is not None]
    require(proposals, "no-rule")
    require(len(proposals) == 1, "conflicting-rules")
    name, result, includes = proposals[0]
    require(result.startswith("{") and result.endswith("}") and not TAG.search(result)
            and not re.search(r"#|\bSimulation\b|\busing enum\b|std::(?:span|bit_cast)\b", result),
            "invalid-replacement")
    return name, result, sorted(set(includes))


def candidate(row, header, image, spell, code):
    address = row["rva"]
    require(row["status"] == "implemented" and len(row["records"]) == 1
            and row["records"][0]["status"] == "implemented", "incomplete-record")
    require(len(row["ast"]) == 1, "ambiguous-source")
    a, = row["ast"]
    m = row["native"]
    require(a["owner"] == row["owner"] and a["name"] == m["name"] and not a["operation"]
            and not m.get("artificial") and not a["variadic"] and not a["ref"] and not a["volatile"]
            and a["kind"] == "method" and len(a["params"]) == len(m["params"]), "unsupported-signature")
    require(a["simulation"] or a["body_simulation"], "missing-simulation-evidence")
    require(header and f"// XP2 declaration {address}\n" in
            contents(BASE / "generated/include" / header).decode(), "missing-declaration")
    linkage = linkage_at(m, {symbol for symbol, _ in image.raw[address]})
    require(linkage and address in image.index, "missing-symbol")
    source = Path(a["file"])
    require(source.parts[0] in {"src", "include"} and ".." not in source.parts, "nonproduction-source")
    body = source_body(row, contents(ROOT / source))
    rule, result, includes = apply(row, body, code)
    return dict(status="staged", rule=rule, source=a["file"], header=header,
                output="src/" + header[:-4] + ".cpp", includes=includes, linkage=linkage,
                evidence="transform", body=method_definition(row, result, spell, header))


def collect(owners, replay=None):
    tree = BASE / "generated"
    if replay is not None:
        addresses = set(replay)
        installed = set()
    else:
        installed = reserved(ROOT / "native/src")
        with (BASE / "progress/remaining.tsv").open() as stream:
            addresses = {r["rva"] for r in csv.DictReader(stream, delimiter="\t")
                         if r["reason"] == "simulation_dependency"}
    methods = defaultdict(list)
    for row in rows(BASE / "audit/methods.jsonl"):
        if row["rva"] in addresses:
            methods[row["rva"]].append(row)
    image = Native()
    spell = Spellings(list(rows(BASE / "aliases.jsonl")))
    homes = {r["name"]: r["header"] for r in rows(tree / "coverage.jsonl") if r["header"]}
    symbols = defaultdict(list)
    results = {}
    for addr, group in methods.items():
        row = group[0]
        if not re.match(owners, row["owner"]):
            continue
        if row["signature"] not in ("exact", "mechanical") and not transform_objects.identity_signature(row):
            continue
        families = {dep for a in row["ast"] for item in a["simulation"] + a["body_simulation"]
                    for dep in re.findall(r"\bSimulation::(\w+)", item)}
        result = results[addr] = dict(rva=addr, owner=row["owner"], method=row["method"],
                                      signature=row["signature"], dependencies=sorted(families))
        try:
            require(len(group) == 1, "shared-address")
            require(addr not in installed, "already-installed")
            code = image.body(addr) if addr in image.index else ()
            result.update(instructions=len(code), indirect=sum(
                bool(re.match(r"^(?:call|jmp) (?![0-9a-f]+(?: |$))", insn)) for insn in code))
            result.update(candidate(row, homes.get(row["owner"]), image, spell, code))
            symbols[result["linkage"]].append(result)
        except Skip as why:
            result.update(status="skipped", reason=str(why))
    for group in symbols.values():
        if len(group) > 1:
            for result in group:
                result.update(status="skipped", reason="shared-symbol")
    return results


def replay_installed():
    """Check rule reproducibility without staging, overwriting or compiling native files."""
    with (ROOT / "native/ports.tsv").open() as stream:
        ports = {r["rva"]: r for r in csv.DictReader(stream, delimiter="\t") if r["evidence"] == "transform"}
    results = collect(".*", replay=ports)
    failures = {}
    for addr, port in ports.items():
        result = results.get(addr)
        if not result or result["status"] != "staged":
            failures[addr] = result["reason"] if result else "no compatible audit row"
            continue
        if result["linkage"] != port["linkage"]:
            failures[addr] = "changed symbol"
            continue
        source = contents(ROOT / "native" / port["output"]).decode()
        _, marker, site = source.partition("// Linux XP2 RVA " + addr + "\n")
        body = result["body"]
        if not marker or body[body.index("{"):] not in site.partition("// Linux XP2 RVA ")[0]:
            failures[addr] = "changed body or missing address"
    if failures:
        raise SystemExit(f"{len(failures)} replay failures: {list(failures.items())[:10]}")
    print(f"Reproduced {len(ports)} installed method bodies")


def worklist(results):
    """Group unresolved methods by native owner, retaining the evidence needed for review."""
    stream = io.StringIO()
    fields = ("owner", "method", "rva", "signature", "instructions", "indirect", "reason", "dependencies")
    writer = csv.DictWriter(stream, fields, delimiter="\t", lineterminator="\n", extrasaction="ignore")
    writer.writeheader()
    for result in sorted(results.values(), key=lambda r: (r["owner"], r["method"], r["rva"])):
        if result["status"] == "skipped" and result["reason"] != "already-installed":
            writer.writerow(dict(result, dependencies=",".join(result["dependencies"])))
    return stream.getvalue()


def run(args):
    if args.replay:
        return replay_installed()
    out = BASE / "transform"
    out.mkdir(exist_ok=True)
    results = collect(args.owners)
    counts = Counter(r.get("reason", r.get("rule")) for r in results.values())
    staged = sum(r["status"] == "staged" for r in results.values())
    print(f"{staged} staged from {len(results)} eligible definitions", flush=True)
    print(json.dumps(counts, sort_keys=True), flush=True)
    update(out / "summary.json", json.dumps(counts, indent=2, sort_keys=True) + "\n")
    update(out / "worklist.tsv", worklist(results))
    emit(out, results, set())
    if not staged or args.preview:
        return
    subprocess.run([sys.executable, "-B", Path(__file__).with_name("check.py"),
                    "--ports", out, "-j", str(args.j)], cwd=ROOT, check=True)
    if args.install:
        publish(out, ROOT / "native")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--owners", default=".*", help="native class regex")
    parser.add_argument("-j", type=int, default=3)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--replay", action="store_true", help="check every installed transformation")
    mode.add_argument("--preview", action="store_true", help="stage only, without compiling")
    mode.add_argument("--install", action="store_true", help="publish after compiler and symbol checks")
    run(parser.parse_args())
