"""Locate previously studied XP2 functions in the supplied Linux research."""
from collections import defaultdict
import bisect
import csv
import hashlib
import json
from pathlib import Path

STUDY = Path(__file__).resolve().parents[2] / "c6-re"
CORE = "libGameCore_XP2.so-614d46"


def records(node, xp2=False):
    if isinstance(node, list):
        for item in node:
            if isinstance(item, (list, dict)):
                yield from records(item, xp2)
    elif isinstance(node, dict):
        module = node.get("program") or node.get("binary_name") or node.get("module")
        if isinstance(module, str):
            if module.lower() in ("host", "civ6", "civ6-96b377", "/civ6-96b377"):
                return
            xp2 = module.lstrip("/") in (CORE, "libGameCore_XP2.so", "gamecore", "core", "xp2")
        if "address" in node or "rva" in node:
            yield node, xp2
        for item in node.values():
            if isinstance(item, (list, dict)):
                yield from records(item, xp2)


def collect(out, image, sizes):
    # In this image the RX segment starts at file offset and virtual address 0.
    data = image.read_bytes()
    seen = defaultdict(set)
    sources = set()
    for path in sorted((STUDY / "evidence/linux").glob("*.json")):
        try:
            report = json.loads(path.read_bytes())
        except (ValueError, UnicodeError):
            continue
        for row, xp2 in records(report):
            raw = row.get("address", row.get("rva"))
            try:
                addr = int(raw, 16) if isinstance(raw, str) else int(raw)
            except (ValueError, TypeError):
                continue
            if addr not in sizes:
                continue
            size = row.get("bytes", row.get("size"))
            digest = row.get("observed_sha256", row.get("sha256"))
            checked = (isinstance(size, int) and 0 < size <= sizes[addr]
                       and digest and hashlib.sha256(data[addr:addr + size]).hexdigest() == digest)
            if checked:
                tag = "audited"
            elif xp2 and any(row.get(k) for k in ("comment", "comment_sha256", "decompiled")):
                tag = "referenced"
            else:
                continue
            if any(key in path.name for key in ("barbarian", "-npc-", "freecities", "free-cities")):
                seen[addr].add("npc")
            seen[addr].add(tag)
            sources.add((addr, tag, path.name))
    annotations = out / "annotations.json"
    starts = sorted(sizes)
    if annotations.exists():
        info = json.loads(annotations.read_text())
        if info["sha256"] != hashlib.sha256(data).hexdigest():
            raise ValueError("annotation image mismatch")
        for site in info["entries"]:
            addr = starts[bisect.bisect_right(starts, site) - 1]
            if addr <= site < addr + sizes[addr]:
                seen[addr].add("annotated")
                sources.add((addr, "annotated", CORE))
    with (out / "prior.tsv").open("w") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["rva", "basis", "source"])
        for addr, tag, source in sorted(sources):
            w.writerow([hex(addr), tag, source])
    return seen


def read(name):
    return json.loads((STUDY / "evidence/linux" / (name + ".json")).read_bytes())


def verify(ok, message):
    if not ok:
        raise ValueError(message)


def registry(digest, names, vtables, relocs, edges):
    abi, obs = read("operation-registry-abi"), read("operation-registry-native-1")
    folder = STUDY / "artifacts/linux-operation-registry"
    static = json.loads((folder / "static-inventory.json").read_bytes())
    runtime = (folder / "native-1.json").read_bytes()
    normalized = json.dumps(static, sort_keys=True, separators=(",", ":")).encode()
    verify(abi["gamecore_sha256"] == obs["gamecore_sha256"] == digest
           and hashlib.sha256(normalized).hexdigest() == abi["static_inventory_sha256"]
           and hashlib.sha256(runtime).hexdigest() == obs["private_report_sha256"],
           "operation registry evidence mismatch")
    prefix = "GameCore::Unit::Operations::"
    order = [names[dest][len(prefix):].partition("::Register(")[0]
             for _, _, dest in edges[0x2d77d80]
             if names[dest].startswith(prefix) and names[dest].endswith("::Register()")]
    verify(order == static["registration_order"], "unexpected XP2 unit operations")
    active = {}
    selected = {r["hash"]: r for r in static["selected_by_hash"]}
    for row in json.loads(runtime)["mapping"]["entries"]:
        choice = selected[row["hash"]]
        owner = prefix + choice["class_name"]
        address_point = vtables[owner][0] + 16
        verify(row["handler_present"] and row["lookup_matches"]
               and row["vtable_rva"] == choice["vtable_rva"] == address_point
               and all(relocs[address_point + off] == row[field] for off, field in
                       ((128, "make_parameters_rva"), (176, "write_rva"), (184, "read_rva"))),
               "loaded operation handler mismatch")
        active[owner] = row["id"]
    verify(len(active) == obs["active_handlers"], "incomplete operation mapping")
    return active


def effects(image, names):
    """Resolve data-driven effects, requirements and collections missing direct callers."""
    import sqlite3
    import struct
    db = STUDY / "artifacts/linux-rules/mod-activation-xp2-constructor-final-1/gameplay.sqlite"
    verify(hashlib.sha256(db.read_bytes()).hexdigest() ==
           "c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e", "wrong rules")
    connection = sqlite3.connect(db.as_uri() + "?immutable=1&mode=ro", uri=True)
    try:
        rules = {r[0] for r in connection.execute("""
            SELECT RequirementType FROM Requirements UNION
            SELECT EffectType FROM DynamicModifiers JOIN Modifiers USING (ModifierType) UNION
            SELECT CollectionType FROM DynamicModifiers JOIN Modifiers USING (ModifierType) UNION
            SELECT Value FROM RequirementArguments WHERE Name = 'CollectionType'""")}
    finally:
        connection.close()
    classes = {}
    with image.open("rb") as f:
        for a, name in names.items():
            if not (name.startswith("GameEffects::") and name.endswith("::GetTypeName()")):
                continue
            # Resolve the signed PC-relative string reference in the eight-byte getter.
            f.seek(a + 3)
            f.seek(a + 7 + struct.unpack("<i", f.read(4))[0])
            token = f.read(256).split(b"\0")[0].decode("ascii")
            if token in rules:
                classes[name.rpartition("::")[0]] = token
    verify(len(classes) > 800, "unexpected effects metadata")
    return classes, sorted(rules - set(classes.values()))


def findings(out, image, digest, names, sizes, edges):
    """Consume targeted RE datasets. All returned addresses are XP2 entries."""
    starts = sorted(sizes)
    tags = defaultdict(set)
    for path in ("phase1-dispatch-roots", "phase1-cache-roots", "rng-inventory",
                 "reporting-gameplay-scope", "load-archive-gameplay-scope",
                 "local-gameplay-scope-review", "unit-operation-legality", "unit-operation-aftermath"):
        report = read(path)
        verify(report["gamecore_sha256"] == digest, "mismatched " + path)
    archive = read("load-archive-gameplay-scope")
    verify(read("local-gameplay-scope-review")["acceptance"]["bounded_metadata_exclusions"]
           and archive["checks"]["all_49_clear_slots_are_ret"], "incompatible local profile")
    for row in archive["typed_clear_slots"]:
        tags[int(row["clear_delta"], 16)].add("dirty-metadata")
    for kind in ("unit-operation-legality", "unit-operation-aftermath"):
        for row in read(kind)["methods"]:
            if not row["name"].startswith("FixedPoint."):
                tags[int(row.get("address") or row["rva"], 16)].add(kind)

    phase = read("phase1-cache-roots")
    for row in phase["methods"] + [phase["engine_utility_sendmap"]["site"]]:
        if row["module"] == "game":
            site = int(row["address"], 16)
            a = starts[bisect.bisect_right(starts, site) - 1]
            verify(a <= site < a + sizes[a], "phase 1 site not covered")
            tags[a].add("cache-dispatch")
    host = read("lua-callback-inventory/host")
    roots = read("phase1-dispatch-roots")
    verify(host["input"]["sha256"] == roots["host_sha256"], "wrong host")
    for t in roots["translator"]["registrations"]:
        verify(any(int(r["reporting_hash"], 16) == int(t["key"], 16)
                   and r["translator_address"] == t["translator"]
                   and any(p["event_id"] == t["event"] for p in r["published_events"])
                   for r in host["reporting_translators"]), "unmatched host translator")

    rng = read("rng-inventory")
    for row in rng["direct_calls"]:
        caller, site = int(row["caller_address"], 16), int(row["site"], 16)
        target = row["target"].removesuffix("@plt")
        if not target.startswith("Math::"):
            verify(any(pc == site and names[dst] == target for pc, _, dst in edges[caller]),
                   f"RNG site mismatch {site:x}")
            tags[caller].add("rng-caller")
    for r in rng["methods"]:
        a = int(r["address"], 16)
        if a in (0x2662460, 0x28e8af0, 0x290caf0, 0x29f5750, 0x29fb8d0, 0x2cb5400,
                 0x2d01c30, 0x2d01da0, 0x2d7b4d0, 0x2661150):
            tags[a].add("rng-owner")

    core = read("lua-callback-inventory/gamecore")
    config = read("lua-callback-inventory/dynamic")
    trace = read("lua-runtime-trace/analysis/base30-v6")
    verify(core["target"]["sha256"] == config["native_target_sha256"] == digest
           and digest in {r["sha256"] for r in trace["static_symbol_images"]}, "wrong Lua target")
    observations = {(r["identity"]["namespace"], r["identity"]["name"]): r["count"]
                    for r in trace["observations"] if r["kind"] == "named_dispatch"}
    dynamic = {r["native_callsite"]: r for r in config["families"]}
    congress = {r["name"] for r in read("worldcongress-callback-scope")["callbacks"]}
    host_slots = {r["offset"]: r["address"] for r in host["script_system_vtable"]}
    with (out / "lua.tsv").open("w") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow("rva site namespace callback route host_va workload_entries congress_handlers".split())
        for r in core["callbacks"]:
            a, site = int(r["caller_rva"], 16), r["site_rva"]
            verify(a <= int(site, 16) < a + sizes[a], "wrong callback owner")
            family = dynamic.get(site)
            key = (r["namespace"], r["name"])
            methods = set(family["stock_names"]) if family else {r["name"]}
            matches = methods & congress
            tags[a].add("lua-emitter")
            if key in observations:
                tags[a].add("lua-traced")
            if matches or r["namespace"] == "MapScript global":
                tags[a].add("lua-gameplay")
            w.writerow((hex(a), site, r["namespace"], family["id"] if family else r["name"],
                        r["dispatch"], host_slots.get(r.get("slot"), ""),
                        observations.get(key, ""), ",".join(sorted(matches))))
    verify(set(tags) <= names.keys(), "unmapped prior findings")
    return tags
