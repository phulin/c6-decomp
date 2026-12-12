"""Replay a hash-pinned capture of XP2 movement queries and phase states."""

from hashlib import sha256
from itertools import chain
import json
import os
from pathlib import Path
import subprocess
import sys

ROOT = Path(os.environ.get("C6_RE_DIR", Path(__file__).resolve().parents[2] / "c6-re"))
CAPTURE = ROOT / "artifacts/linux-movement-cost/native-expanded-cost-1/facts.jsonl"
DIGEST = "5d3a5d2b9572269693484dfc439738c25887b0b4599692cf0a477b9aad791767"


def plot(p):
    yield from (p["x"], p["y"], p["is_city"], p["is_water"], p["has_city_attributes"],
                p["city_domain_valid"], p["district_complete"])
    for name in ("district_free_embark", "terrain_cost", "feature_change", "improvement_change"):
        yield p[name] is not None
        if p[name] is not None:
            yield p[name]
    route = p["route"]
    yield route is not None
    if route:
        yield from (route["pillaged"], route["bridged"], route["movement_cost_float_bits"])


def inputs(grid, case):
    p = case["parameters"]
    yield from (p["city_movement_cost"], p["movement_river_cost"], p["movement_portal_cost"],
                p["movement_embark_cost"])
    yield from (grid["map_width"], grid["map_height"], grid["wrap_x"], grid["wrap_y"])
    yield from plot(case["from"])
    yield from plot(case["to"])
    yield from (case["terrain_ignore_index"], case["feature_ignore_index"], len(case["members"]))
    for member in case["members"]:
        if not member["found"] or member["actual_unit_id"] != member["id"]:
            raise ValueError("unexpected missing or aliased member")
        yield from (member["id"], member["escort"], member["rivers"], member["shores"])
        for name in ("invalid_terrain_bits", "ignore_terrain_bits", "ignore_feature_bits"):
            yield "".join(map(str, member[name]))
    budget, edge = case["budget"], case["edge"]
    yield from (case["formation"]["can_embark"], edge["river_crossing"],
                edge["source_portal_has_exit_at_destination"], budget["base_moves"],
                budget["max_moves"], budget["remaining"], budget["exit_moves"],
                case["is_slowed_by_zoc"])


def outputs(case):
    f = case["formation"]
    yield from (f["ignore_terrain"], f["ignore_feature"], f["ignore_rivers"], f["ignore_shores"])
    yield from (case["edge"]["adjacent"], case["edge"]["bridge_between"])
    yield from case["initial"]
    yield from chain.from_iterable(case["phases"])
    yield from (case["phased_final"], case["no_zoc_final"], case["full_final"],
                case["values_overload_final"])
    yield from case["aware_values"]


def replay(executable):
    data = CAPTURE.read_bytes()
    if sha256(data).hexdigest() != DIGEST:
        raise ValueError(f"unexpected XP2 movement capture at {CAPTURE}")
    rows = map(json.loads, data.splitlines())
    header, grid = next(rows), next(rows)
    if not header["execute"] or header["options"] != 0 or grid["kind"] != "attestation":
        raise ValueError("unexpected capture settings")
    requests, expected = [], []
    summary = None
    for case in rows:
        if case["kind"] == "case":
            requests.append(" ".join(v if isinstance(v, str) else str(int(v))
                                     for v in inputs(grid, case)))
            expected.append(list(map(int, outputs(case))))
        elif case["kind"] == "summary":
            summary = case
    if (not summary or summary["status"] != 0 or not summary["known_rng_equal"]
            or summary["rng_before"] != summary["rng_after"] + summary["map_rng_after"]):
        raise ValueError("incomplete movement capture or changed observed RNG state")
    if len(requests) != 7461:
        raise ValueError("missing XP2 movement cases")
    result = subprocess.run([executable, "--capture"], input="\n".join(requests) + "\n",
                            text=True, check=True, timeout=300, stdout=subprocess.PIPE)
    for i, (native, row) in enumerate(zip(expected, result.stdout.splitlines(), strict=True)):
        actual = list(map(int, row.split()))
        if native != actual:
            raise ValueError(f"case {i}, native {native}, C++ {actual}, inputs {requests[i]}")
    print(f"Matched {len(expected)} XP2 movement queries and {9 * len(expected)} phase states")


def restore(executable):
    path = ROOT / "artifacts/linux-loaded-upkeep/native-consumer-38215/actual-restore-movement.jsonl"
    data = path.read_bytes()
    if sha256(data).hexdigest() != "f7f8f97ae5789d63d2a01e0c4a5705fd8d47e2cc0a017de886c2e0b249fa60bb":
        raise ValueError(f"unexpected XP2 restore capture at {path}")
    header, _, before, after, summary = map(json.loads, data.splitlines())
    if (header["native_target_rva"] != "0x26af6c0" or not summary["native_completed"]
            or before["known_rng_raw"] != after["known_rng_raw"]
            or [m["id"] for m in before["formation_members"]] != [before["current_id"]]):
        raise ValueError("unexpected restoration profile")

    def fields(frame):
        return {row["name"]: bytes.fromhex(row["raw"])
                for row in frame if len(row["raw"]) <= 8}

    def number(raw):
        return int.from_bytes(raw, "little", signed=True)

    def state(snapshot):
        unit = fields(snapshot["unit_fields"])
        group = fields(snapshot["formation_fields"])
        return list(map(number, (unit["m_xMovesRemaining"], unit["m_bEligibleToHeal"],
                                 unit["m_iAttacksRemaining"], unit["m_bNeedsAttention"],
                                 group["m_xMovesRemaining"], group["m_bHasMoved"],
                                 group["m_bHasMovedIntoZOC"])))

    unit = {row["name"]: bytes.fromhex(row["raw"]) for row in before["unit_fields"]}
    moves, eligible, attacks, attention, *group = state(before)
    args = [before["current_id"], number(unit["m_formationID"]), before["current_configuration_level"],
            before["max_moves_before"], int.from_bytes(unit["m_eActivity"], "little"),
            moves, eligible, unit["m_kHealthModifiers"][12], attacks, number(unit["m_kCombatModifers"][:4]),
            number(unit["m_iMoveAfterAttacking"]), attention, *group]
    result = subprocess.run([executable, "--restore"], input=" ".join(map(str, args)) + "\n",
                            text=True, check=True, timeout=300, stdout=subprocess.PIPE)
    actual = list(map(int, result.stdout.split()))
    if actual != state(after):
        raise ValueError(f"restore, native {state(after)}, C++ {actual}")
    print("Matched seven fields after one XP2 unit movement restoration")


if __name__ == "__main__":
    replay(sys.argv[1])
    restore(sys.argv[1])
