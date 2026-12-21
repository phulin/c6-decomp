"""Resolve shared C++ template bodies through reviewed assembly groups."""
from collections import defaultdict
import re

from class_assembly import read_tsv

MARKER = re.compile(r"^\s*//\s*Linux XP2 template\s+(\S+)\s*$")


def bindings(root, problems, *, singleton_sites=None):
    """An operation is a C++ implementation shared by one or more assembly variants.

    A dash identifies a separately tagged adapter. Its ordinary RVA marker and
    function record remain mandatory. The two indexes are local to each folder.
    """
    singleton_sites = singleton_sites or {}
    result = defaultdict(list)
    seen = set()
    base = root / "docs/templates"
    folders = {p.parent for name in ("addresses.tsv", "archetypes.tsv") for p in base.rglob(name)}
    for folder in sorted(folders):
        if not all((folder / name).is_file() for name in ("addresses.tsv", "archetypes.tsv")):
            problems.append(f"{folder}: incomplete template indexes")
            continue
        groups = {}
        for row in read_tsv(folder / "archetypes.tsv"):
            key = row["archetype"]
            if not key or key in groups or not row["operation"]:
                problems.append(f"{folder}: duplicate or incomplete template group {key}")
            groups[key] = row
        members = defaultdict(set)
        for row in read_tsv(folder / "addresses.tsv"):
            address, key = row["rva"], row["archetype"]
            if address in seen or not re.fullmatch("0x[0-9a-f]+", address):
                problems.append(f"{address}: duplicate or invalid template address")
            seen.add(address)
            if key not in groups:
                problems.append(f"{address}: missing template group {key}")
                continue
            members[key].add(address)
            operation = row.get("operation") or groups[key]["operation"]
            # An adapter in the simulator can be a native template with
            # just one emitted specialization. Require both markers in the
            # same native file and an independently reviewed one-member group.
            if (operation == "-" and groups[key]["count"] == "1" and
                    (key, address) in singleton_sites):
                operation = key
            result[operation].append(address)
        for key, group in groups.items():
            if str(len(members[key])) != group["count"] or group["example"] not in members[key]:
                problems.append(f"{folder}: wrong membership or example for {key}")
    return result


def expand(root, sites, found, problems):
    operations = bindings(root, problems)
    for operation in sorted(operations.keys() | sites.keys()):
        addresses = operations.get(operation, ())
        if operation == "-":
            for address in addresses:
                if not found[address]["implementation"]:
                    problems.append(f"{address}: missing template adapter RVA")
            continue
        if not addresses or len(sites.get(operation, ())) != 1:
            problems.append(f"{operation}: expected one template definition and at least one address")
            continue
        for address in addresses:
            found[address]["implementation"].extend(sites[operation])
