"""Compare native C++ functions against Linux XP2 without linking the simulator."""
import argparse
from collections import Counter, defaultdict
import csv
import json
import re
from pathlib import Path
import subprocess
import sys

from eastl_flags import INCLUDE
from match_build import DEFAULT_PROFILE, PROFILES, ROOT, TREE, compile_sources, sample
from match_diff import difference, inline_frames
from match_elf import (PLT32, Image, Object, abi_peer, closure_key, compare, host_symbols,
                       linked_aliases, short_tail_jump, verified_peer, verify_short_tail)

sys.path.insert(0, str(ROOT / "tools"))
from inventory import IMAGE, MODULE
from host_audit import EXECUTABLE_SHA256

MATCHES = {"exact", "relocated"}


def select(args):
    with (ROOT / "native/ports.tsv").open() as stream:
        rows = list(csv.DictReader(stream, delimiter="\t"))
    if args.calibrate:
        files = sample(args.loops)
        selected = [dict(r, split=files[r["output"]]) for r in rows if r["output"] in files]
        if {r["output"] for r in selected} != set(files):
            raise ValueError("calibration files missing from native/ports.tsv")
        return selected
    if args.file or args.all:
        if args.all:
            return [dict(row, split="registered") for row in rows]
        files = defaultdict(list)
        for filename, *addresses in args.file:
            output = str(Path(filename).resolve().relative_to(ROOT / "native"))
            files[output].extend(hex(int(address, 16)) for address in addresses)
        if args.rvas:
            if len(files) != 1:
                raise ValueError("put each RVA immediately after its --file path")
            files[next(iter(files))].extend(args.rvas)
        selected = [dict(row, split="registered") for row in rows if row["output"] in files]
        owners = {row["rva"]: row["output"] for row in rows}
        for output, addresses in files.items():
            for addr in addresses:
                if addr not in owners:
                    owners[addr] = output
                    selected.append(dict(rva=addr, output=output, linkage="", split="requested"))
                elif owners[addr] != output:
                    raise ValueError(f"{addr} already belongs to {owners[addr]}")
        missing = files.keys() - {row["output"] for row in selected}
        if missing:
            raise ValueError(f"no registered functions for {sorted(missing)}")
        return selected
    by_rva = {row["rva"]: row for row in rows}
    selected = []
    for addr in dict.fromkeys(args.rvas):
        row = by_rva.get(addr)
        if not row:
            if not (args.source or args.object):
                raise ValueError(f"{addr} has no registered source. Supply --source or --object.")
            row = dict(rva=addr, output="", linkage="")
        selected.append(dict(row, split="requested"))
    return selected


def identify(image, obj, rva, linkage):
    if linkage:
        found = [s for s in image.functions.get(linkage, ()) if s.value == rva]
    else:
        # Unregistered definitions can be compared before updating the port table.
        found = [s for name in obj.functions for s in image.functions.get(name, ()) if s.value == rva]
        # Complete and base destructors can share a body. Require identical object spans.
        if len(found) > 1:
            spans = {(s.section, s.value, s.size) for sym in found for s in obj.functions[sym.name]}
            if len(spans) == 1 and len({s.size for s in found}) == 1:
                found = found[:1]
    if len(found) != 1:
        raise ValueError(f"{rva:#x}: expected one matching XP2 symbol, found {len(found)}")
    sym, = found
    candidates = obj.functions.get(sym.name, ())
    if len(candidates) != 1:
        raise ValueError(f"{rva:#x}: expected one definition of {sym.name}, found {len(candidates)}")
    return sym, candidates[0]


def summarize(results):
    counts = Counter(r["status"] for r in results)
    return dict(total=len(results), matches=sum(counts[k] for k in MATCHES),
                **{key: counts[key] for key in ("exact", "relocated", "unresolved", "different", "missing")})


def brief_differences(profile, results):
    """Demangle only nonmatches in one process, keeping the full report intact."""
    rows = [r for r in results if r["status"] not in MATCHES]
    if not rows:
        return []
    names = subprocess.check_output(["c++filt", "-p"], text=True,
                                    input="".join(r["linkage"] + "\n" for r in rows)).splitlines()
    lines = []
    for r, name in zip(rows, names, strict=True):
        size = ""
        if "candidate_size" in r:
            size = f" {r['original_size']}/{r['candidate_size']} B"
        if r.get("unresolved"):
            size += f" {len(r['unresolved'])} unresolved"
        lines.append(f"{profile} {r['rva']} {r['status']}{size}  {name}")
    return lines


def mismatch_report(profiles):
    """Group all nonmatching bodies from one comparison by profile and file."""
    for profile, detail in profiles.items():
        rows = [r for r in detail["results"] if r["status"] not in MATCHES]
        groups = defaultdict(list)
        for row, heading in zip(rows, brief_differences(profile, rows), strict=True):
            groups[row["source"]].append((heading, row))
        for source, entries in groups.items():
            yield f"=== {source} ({len(entries)})"
            for heading, row in entries:
                yield heading.rstrip()
                yield row["error"] if "error" in row else row["diff"]
                yield ""


def callback_diagnostics(image, obj, source, aliases, limit, compact):
    """Show marked lambda operators independently of parent relocation scoring."""
    markers = {int(addr, 16) for addr in re.findall(
        r"^\s*// Linux XP2 RVA (0x[0-9a-f]+)\b", source.read_text(), re.M)}
    operators = defaultdict(list)
    for name, symbols in obj.functions.items():
        if name.startswith("_ZZ") and (key := closure_key(name)) and "$_clE" in key:
            operators[key].extend(symbols)
    for name, symbols in image.functions.items():
        if not name.startswith("_ZZ") or not (key := closure_key(name)) or "$_clE" not in key:
            continue
        for target in symbols:
            if target.value not in markers:
                continue
            label = f"callback {target.value:#x}"
            candidates = operators.get(key, ())
            if not candidates:
                signature = subprocess.check_output(["c++filt", name], text=True).strip()
                print(f"{label} no matching signature: {signature}")
            # A signature can occur multiple times. Never pick a pair by
            # ordinal or feed these diagnostics into the comparison results.
            for sym in candidates:
                result = compare(image, target, obj, sym, aliases)
                ordinal = re.search(r"\$_\d+", sym.name)[0]
                print(f"{label} vs {ordinal} {result.status} {target.size}/{sym.size} B")
                if not compact and result.status not in MATCHES:
                    print(difference(result, target.value, image.labels, limit, image.rodata_text))


def build(args, sources, profiles, *, common_text=False):
    return compile_sources(sources, profiles, args.tree, args.j, eastl=args.eastl_include,
                           inline_get=args.inline_get, inline_assign=args.inline_assign,
                           includes=args.include, common_text=common_text)


def verified_text(image, obj, aliases):
    """Prove the layout and contents of every function in one unsplit .text."""
    base = None
    verified = {}
    for name, entries in obj.functions.items():
        for sym in entries:
            if obj.sections[sym.section].name != ".text":
                continue
            peers = image.functions.get(name, ())
            if len(entries) != 1 or len(peers) != 1:
                return {}
            peer, = peers
            if peer.size != sym.size or peer.info != sym.info:
                return {}
            if base is None:
                base = peer.value - sym.value
            if base + sym.value != peer.value:
                return {}
            result = compare(image, peer, obj, sym, aliases)
            if result.status not in MATCHES:
                return {}
            verified[peer] = result
    return verified


def needed_variants(image, obj, names, linked):
    # Local helpers are verified recursively. Include their references
    # so that a file run has the same alias proofs as a full-tree run.
    sections = {sym.section for name in names for sym in obj.functions.get(name, ())}
    sections.update(sec for sec, members in obj.locals.items() if any(s.info == 2 for s in members))
    for section in sections:
        for rel in obj.relocations.get(section, ()):
            name = rel.symbol.name
            if rel.kind != PLT32 or name in image.plt or name in linked:
                continue
            peer = abi_peer(name)
            if peer in image.plt and name not in image.functions and name not in image.imports:
                yield peer, name


def template_aliases(image, objects, needed, aliases):
    """Verify unregistered weak aliases using every definition in the catalog."""
    # An explicit instantiation can export C1 and C2 at the same address,
    # while other users of the template emit C2 alone. Require the actual
    # alias in at least one object and check every emitted body independently.
    names = set(needed) | set(needed.values())
    emitted = defaultdict(list)
    for obj in objects.values():
        for name in names.intersection(obj.functions):
            emitted[name].append(obj)
    verified = {}
    pending = {peer: name for peer, name in needed.items() if emitted[name]}
    while pending:
        proven = {}
        for peer, name in pending.items():
            if not all(verified_peer(image, obj, name, peer, aliases) for obj in emitted[name]):
                continue
            target, = image.functions[peer]
            for obj in emitted[peer]:
                copies = obj.functions[peer]
                if len(copies) != 1 or copies[0].info != 34:
                    break
                if name in obj.functions:
                    if obj.functions[name][0].info != 34:
                        break
                elif compare(image, target, obj, copies[0], aliases).status not in MATCHES:
                    break
            else:
                proven[peer] = name
        if not proven:
            break
        for peer, name in proven.items():
            aliases[name] = verified[name] = (peer, "candidate")
            del pending[peer]
    return verified


def candidate_aliases(args, image, groups, objects, profile, linked):
    """Follow registered definitions and prove their ABI variants from the leaves up."""
    needed = {}
    for source, group in groups.items():
        obj = objects[source]
        # The catalog also compares unregistered template instantiations.
        # Include their callees in the same bottom-up ABI proof as the
        # registered methods, even in units without a port row.
        if getattr(args, "catalog", False):
            needed.update(needed_variants(image, obj, obj.functions, linked))
            continue
        # An unregistered --source function has no port row yet. Resolve the
        # same unique symbol as the comparison before following its calls.
        names = []
        for row in group:
            if row["linkage"]:
                names.append(row["linkage"])
            else:
                try:
                    names.append(identify(image, obj, int(row["rva"], 16), "")[1].name)
                except ValueError:
                    # The comparison below reports missing or ambiguous definitions
                    # individually, so one unfinished method needn't abort a batch.
                    continue
        needed.update(needed_variants(image, obj, names, linked))
    if not needed:
        return {}
    definitions = defaultdict(list)
    with (ROOT / "native/ports.tsv").open() as stream:
        for row in csv.DictReader(stream, delimiter="\t"):
            definitions[row["linkage"]].append(ROOT / "native" / row["output"])

    # Only a full catalog build includes all template instantiation units.
    weak = {peer: name for peer, name in needed.items() if peer not in definitions}
    compiled = objects.copy()
    pending = {}
    while needed:
        batch = {peer: definitions[peer][0] for peer in needed if len(definitions[peer]) == 1}
        sources = set(batch.values()) - compiled.keys()
        if sources:
            compiled.update({src: Object(path) for (_, src), path in build(args, sources, [profile]).items()})
        pending.update({peer: (needed[peer], compiled[src]) for peer, src in batch.items()})
        needed = {dep: name for peer, src in batch.items()
                  for dep, name in needed_variants(image, compiled[src], [peer], linked)
                  if dep not in pending}

    # A cycle without an independent proof cannot validate itself.
    aliases = linked.copy()
    verified = {}
    while pending:
        proven = {peer: name for peer, (name, obj) in pending.items()
                  if verified_peer(image, obj, name, peer, aliases)}
        if not proven:
            break
        for peer, name in proven.items():
            aliases[name] = verified[name] = (peer, "candidate")
            del pending[peer]
    if weak and getattr(args, "catalog", False):
        verified.update(template_aliases(image, objects, weak, aliases))
    return verified


def needs_unsplit(obj, result):
    return (short_tail_jump(result) or obj.needs_common_text
            or (result.status == "unresolved" and any(
                label.startswith("reloc 2 .text.") for label in result.unresolved.values())))


def plan_comparisons(args, groups, compiled, image, aliases, profile):
    """Batch common-section builds while preserving per-file comparison order."""
    ready = {}
    sources = []
    if not args.all or args.calibrate or args.object:
        return ready, {}
    for source, group in groups.items():
        obj = compiled[source]
        for row in group:
            rva = int(row["rva"], 16)
            try:
                original, candidate = identify(image, obj, rva, row["linkage"])
            except ValueError:
                continue  # Report missing definitions in the normal output pass.
            obj.needs_common_text = False
            result = compare(image, original, obj, candidate, aliases)
            if needs_unsplit(obj, result):
                # The first such call can provide new evidence for later
                # methods in this file, so leave the rest for the output pass.
                sources.append(source)
                break
            ready[source, rva] = result
    paths = build(args, sources, [profile], common_text=True) if sources else {}
    return ready, paths


def copy_baseline(path, profile):
    """Previously verified, unregistered RVAs for a focused object check."""
    with path.open() as stream:
        report = json.load(stream)
    if report.get("image_sha256") != MODULE:
        raise ValueError("copy baseline must use the pinned XP2 image")
    try:
        rows = report["profiles"][profile]["catalog"]["results"]
    except KeyError as error:
        raise ValueError(f"copy baseline needs a full {profile} catalog") from error
    return {row["rva"] for row in rows
            if row["group"] != "registered" and row["status"] in MATCHES}


def emitted_copies(image, obj, group, baseline):
    """Recheck shared symbols in this object even if another file also emits them."""
    selected = {row["rva"] for row in group}
    for name, symbols in obj.functions.items():
        if not any(sym.info in (18, 34) for sym in symbols):
            continue
        for original in image.functions.get(name, ()):
            addr = hex(original.value)
            if addr in baseline and addr not in selected:
                yield dict(rva=addr, linkage=name, split="copies")


def run(args):
    rows = select(args)
    groups = defaultdict(list)
    for row in rows:
        source = args.source or args.object or ROOT / "native" / row["output"]
        groups[source].append(row)
    if args.catalog:
        from match_catalog import catalog, coverage, sources
        for source in sources(ROOT, args.tree):
            groups.setdefault(source, [])
    profiles = args.profile or (list(PROFILES) if args.calibrate else [DEFAULT_PROFILE])
    if args.object:
        profiles = ["object"]
        objects = {("object", args.object): args.object}
    else:
        objects = build(args, groups, profiles)
    image = Image(args.image, MODULE, ROOT / "target/reconstruction/match/units")
    if args.catalog:
        addresses, details = catalog(ROOT, image)
    host_path = args.host or args.image.with_name("Civ6")
    host = host_symbols(host_path, EXECUTABLE_SHA256) if args.host or host_path.is_file() else None
    linked = linked_aliases(image, host)
    report = dict(image_sha256=MODULE, host_sha256=EXECUTABLE_SHA256 if host else None, profiles={})
    if not args.object:
        report.update(eastl_include=str(args.eastl_include.resolve()), inline_get=args.inline_get,
                      inline_assign=args.inline_assign, includes=args.include)
    if args.calibrate:
        report["checkout"] = subprocess.check_output(
            ["git", "rev-parse", "HEAD"], cwd=ROOT, text=True).strip()
        print(f"{'profile':<17} {'calibration':>12} {'validation':>12} {'total':>11} "
              f"{'exact':>7} {'reloc':>7} {'unresolved':>11} {'different':>10}")
    frames = {}
    matched = True
    original_groups = groups
    for profile in profiles:
        results = []
        compiled = {source: Object(objects[profile, source]) for source in groups}
        if args.check_copies:
            baseline = copy_baseline(args.check_copies, profile)
            groups = {src: rows + list(emitted_copies(image, compiled[src], rows, baseline))
                      for src, rows in original_groups.items()}
        aliases = linked.copy()
        if not args.object:
            aliases.update(candidate_aliases(args, image, groups, compiled, profile, linked))
        ready, common_paths = plan_comparisons(args, groups, compiled, image, aliases, profile)
        for source, group in groups.items():
            obj = compiled[source]
            common = None
            if args.callbacks:
                callback_diagnostics(image, obj, source, aliases, args.limit, args.brief or args.quiet)
            for row in group:
                rva = int(row["rva"], 16)
                try:
                    xp2, sym = identify(image, obj, rva, row["linkage"])
                except ValueError as error:
                    if not (args.file or args.all):
                        raise
                    results.append(dict(rva=row["rva"], linkage=row["linkage"], split=row["split"],
                                        source=str(source.relative_to(ROOT)), status="missing", error=str(error)))
                    print(error, file=sys.stderr)
                    if not args.catalog:
                        matched = False
                    continue
                obj.needs_common_text = False
                c = ready.pop((source, rva), None)
                if c is None:
                    c = compare(image, xp2, obj, sym, aliases)
                # The assembler can only shorten local jumps when both ends
                # are in the same section. Recompile once per affected file.
                unsplit = False
                if not args.object and not args.calibrate and needs_unsplit(obj, c):
                    if common is None:
                        paths = common_paths if args.all else build(args, [source], [profile], common_text=True)
                        obj.common_text = Object(paths[profile, source])
                        common = verified_text(image, obj.common_text, aliases)
                    if short_tail_jump(c):
                        proven = verify_short_tail(image, obj.common_text, xp2, c, aliases)
                        if proven:
                            c = proven
                            unsplit = True
                    elif xp2 in common:
                        c = common[xp2]
                        unsplit = True
                    else:
                        # A local callee can have a verified shared-section body
                        # even when unrelated functions in this file still differ.
                        c = compare(image, xp2, obj, sym, aliases)
                result = dict(rva=row["rva"], linkage=xp2.name, split=row["split"],
                              source=str(source.relative_to(ROOT) if source.is_relative_to(ROOT) else source),
                              original_size=len(c.original), candidate_size=len(c.candidate),
                              status=c.status, relocations=c.relocations, unresolved=c.unresolved)
                if unsplit:
                    result["common_text_symbols"] = len(common) if xp2 in common else 1 + len({
                        p["address"] for p in c.evidence.values() if p.get("common_text")
                    })
                if c.evidence:
                    result["evidence"] = c.evidence
                if c.unverified_variants:
                    result["unverified_variants"] = c.unverified_variants
                if args.diff_report and c.status not in MATCHES:
                    result["diff"] = difference(c, rva, image.labels, args.limit, image.rodata_text)
                results.append(result)
                if not args.catalog:
                    matched &= c.status in MATCHES
                if not args.calibrate and not args.all and not args.brief:
                    print(f"{profile} {rva:#x} {c.status}  XP2 {len(c.original)} B, "
                          f"candidate {len(c.candidate)} B, {c.relocations} relocations")
                    if not args.quiet:
                        for offset, pair in c.unverified_variants.items():
                            print(f"  +{offset:#x} unverified {pair['symbol']} vs {pair['peer']}")
                        for offset, proof in c.evidence.items():
                            label = proof.get("source", "local") + " " + proof["kind"]
                            print(f"  +{offset:#x} {label} {proof['symbol']} -> "
                                  f"{proof.get('peer', proof.get('address'))}")
                    if args.inlines:
                        if rva not in frames:
                            frames[rva] = inline_frames(args.image, c.original, rva)
                        result["inlines"] = frames[rva]
                        for frame in frames[rva]:
                            print("  XP2 inline {rva} {file}:{line} {function}".format(**frame))
                    if c.status not in MATCHES and not args.quiet:
                        print(result.get("diff") or difference(c, rva, image.labels, args.limit, image.rodata_text))
        # Keep evidence from all compiled definitions for alias and call
        # verification. Only put in-scope functions into the mismatch list.
        registered = results
        if args.catalog:
            results = [r for r in registered if details.get(r["rva"], {}).get("scope") == "in"]
        stats = summarize(results)
        splits = {split: summarize([r for r in results if r["split"] == split])
                  for split in sorted({r["split"] for r in results})}
        report["profiles"][profile] = dict(flags=PROFILES.get(profile), summary=stats,
                                           splits=splits, results=results)
        if args.catalog:
            def load_common(source):
                path = ROOT / source
                paths = build(args, [path], [profile], common_text=True)
                return Object(paths[profile, path])

            detail = coverage(addresses, registered, image,
                              {src.relative_to(ROOT): obj for src, obj in compiled.items()},
                              aliases, load_common, details)
            report["profiles"][profile]["catalog"] = detail
            matched &= detail["matches"] == detail["eligible"] and not detail["registered_outside"]
            print(profile, "catalog", detail["total"], "XP2 functions", dict(detail["scope"]))
            print(f'  {detail["matches"]}/{detail["eligible"]} in-scope functions match')
            for group, counts in detail["groups"].items():
                print(" ", group, dict(counts))
        if args.brief:
            for line in brief_differences(profile, results):
                print(line)
        if (args.file or args.all or args.brief) and not args.catalog:
            print(profile, stats)
        if args.calibrate:
            def rate(group):
                return f"{group['matches']}/{group['total']}"
            print(f"{profile:<17} {rate(splits['calibration']):>12} {rate(splits['validation']):>12} "
                  f"{rate(stats):>11} {stats['exact']:7} {stats['relocated']:7} "
                  f"{stats['unresolved']:11} {stats['different']:10}")
    if args.calibrate:
        unique = {r["rva"] for p in report["profiles"].values() for r in p["results"]
                  if r["status"] in MATCHES}
        report["matched_any_profile"] = len(unique)
        print(f"Matched at least once: {len(unique)}/{len(rows)}")
    if args.diff_report:
        args.diff_report.parent.mkdir(parents=True, exist_ok=True)
        args.diff_report.write_text("\n".join(mismatch_report(report["profiles"])))
        print("Mismatch report", args.diff_report)
    dest = args.json
    if args.calibrate and not dest:
        dest = ROOT / "target/reconstruction/match" / ("loops.json" if args.loops else "calibration.json")
    if dest:
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_text(json.dumps(report, indent=2) + "\n")
        print("Report", dest)
    return 0 if args.calibrate or matched else 1


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("rvas", nargs="*", type=lambda s: hex(int(s, 16)))
    scope = parser.add_mutually_exclusive_group()
    scope.add_argument("--file", action="append", nargs="+", metavar="FILE_OR_RVA",
                       help="one .cpp and optional extra RVAs, including all registered addresses (repeatable)")
    scope.add_argument("--all", action="store_true", help="all registered addresses, summaries only")
    scope.add_argument("--calibrate", action="store_true", help="benchmark registered methods on fixed source sets")
    parser.add_argument("--catalog", action="store_true",
                        help="with --all, list every XP2 function and score in-scope addresses across native objects")
    parser.add_argument("--check-copies", type=Path, metavar="REPORT",
                        help="with --file, check emitted copies matched in an earlier --catalog JSON report")
    parser.add_argument("--loops", action="store_true", help="use the separate loop-heavy calibration set")
    parser.add_argument("--profile", action="append", choices=PROFILES, help=f"repeat to compare profiles (default {DEFAULT_PROFILE})")
    candidates = parser.add_mutually_exclusive_group()
    candidates.add_argument("--source", type=Path, help="compile this candidate .cpp instead of the registered file")
    candidates.add_argument("--object", type=Path, help="compare an existing x86-64 ELF object, no compilation")
    parser.add_argument("--eastl-include", type=Path, default=INCLUDE, help="alternate EASTL include root")
    parser.add_argument("--inline-get", action="store_true", help="force inline FAutoVariable::get in codegen only")
    parser.add_argument("--inline-assign", action="store_true",
                        help="force inline FAutoVariable::operator=(const T&) in codegen only")
    parser.add_argument("--include", action="append", default=[], metavar="HEADER",
                        help="expose a template definition to code generation, e.g. FixedPointT.inl (repeatable)")
    parser.add_argument("--tree", type=Path, default=TREE, help="generated declaration tree")
    parser.add_argument("--image", type=Path, default=IMAGE, help="pinned libGameCore_XP2.so")
    parser.add_argument("--host", type=Path, help="pinned Civ6 executable (default beside the XP2 image)")
    parser.add_argument("-j", type=int, default=3)
    parser.add_argument("--limit", type=int, default=48, help="diff lines per method, 0 for unlimited")
    parser.add_argument("--inlines", action="store_true", help="show original inlined callees from DWARF")
    parser.add_argument("--callbacks", action="store_true",
                        help="diagnose lambda bodies marked in --file or --source inputs separately from the score")
    parser.add_argument("--diff-report", type=Path,
                        help="save nonmatching disassembly grouped by file, even with --brief")
    parser.add_argument("--brief", action="store_true", help="list only nonmatches with names and sizes")
    parser.add_argument("--quiet", action="store_true", help="omit disassembly diffs")
    parser.add_argument("--json", type=Path, help="write machine-readable results")
    args = parser.parse_args()
    if args.all and not args.json:
        args.json = ROOT / "target/reconstruction/match/registered.json"
    if args.diff_report and (args.calibrate or (args.json and args.diff_report.resolve() == args.json.resolve())):
        parser.error("--diff-report requires a separate output path and cannot be used with --calibrate")
    if args.check_copies:
        if not args.file:
            parser.error("--check-copies requires --file")
        if any(dest and dest.resolve() == args.check_copies.resolve() for dest in (args.json, args.diff_report)):
            parser.error("write results separately from the copy baseline")
    if args.catalog and not args.all:
        parser.error("--catalog requires --all")
    if args.callbacks and not (args.file or args.source):
        parser.error("--callbacks requires --file or --source")
    if args.brief and (args.inlines or args.calibrate):
        parser.error("--brief cannot be combined with --inlines or --calibrate")
    if args.loops and not args.calibrate:
        parser.error("--loops requires --calibrate")
    if args.calibrate and (args.rvas or args.source or args.object or args.inlines):
        parser.error("--calibrate selects its own sources and addresses and omits inline traces")
    if args.file or args.all:
        if args.source or args.object or (args.all and (args.rvas or args.inlines)):
            parser.error("file selection conflicts with --source and --object, and --all excludes RVAs and --inlines")
    elif not args.calibrate and not args.rvas:
        parser.error("supply an XP2 RVA, --file, --all or --calibrate")
    if args.object and (args.profile or args.inline_get or args.inline_assign or args.include
                        or args.eastl_include != INCLUDE):
        parser.error("compiler options require code generation")
    if args.j < 1 or args.limit < 0:
        parser.error("jobs must be positive and diff limit nonnegative")
    if args.profile:
        args.profile = list(dict.fromkeys(args.profile))
    try:
        return run(args)
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        parser.error(str(error))


if __name__ == "__main__":
    sys.exit(main())
