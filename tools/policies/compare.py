#!/usr/bin/env python3
"""Check that the C++ policies answer as c6-arena's Lua policies do.

Gives both the same decisions, from recorded arena games or made up at random,
and compares each answer. The science policy must also give the same reason,
which holds its score.
"""
import argparse
import json
from pathlib import Path
import random
import re
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
KINDS = """unit_selection production production_control unit research civic commemoration diplomacy trade diplomacy_response
spy_escape rebel_unit player_action city_economy city_purchases city_yield_focus city_combat governor_optional great_work
government_optional government policy policy_optional governor great_person congress city_citizens purchase religion""".split()
WORDS = {
    "role": ["settler", "builder", "trader", "garrison", "scout"], "currency": ["gold", "faith"],
    "person_class": ["scientist", "engineer", "artist"], "resolution_name": ["WC_RES_DIPLOVICTORY", "WC_RES_LUXURY"],
}


def build(program):
    library = next((ROOT / "target/clang6/root").rglob("libc++.a")).parent
    objects = []
    for source in [ROOT / "tools/policies/replay.cpp", *sorted((ROOT / "harness/policies").glob("*.cpp"))]:
        objects.append(program.parent / (source.stem + ".o"))
        subprocess.run([ROOT / "tools/reconstruction/clang6.sh", "-O1", "-fPIC", "-Wall", "-Wextra", "-Werror", "-I", ROOT / "harness",
                        "-c", source, "-o", objects[-1]], check=True)
    subprocess.run(["cc", "-o", program, *objects, library / "libc++.a", library / "libc++abi.a", "-pthread", "-lm", "-ldl",
                    "-lgcc_s"], check=True)
    lines = subprocess.run([program, "fields"], text=True, capture_output=True, check=True).stdout.splitlines()
    return {title: set(names) for title, *names in map(str.split, lines)}


def recorded(path, fields):
    """Decisions of a recorded game, with only what the policies can read."""
    keep = lambda entry, kind: {k: v for k, v in entry.items() if k in fields[kind] and v is not None}
    with path.open() as lines:
        for line in lines:
            row = json.loads(line)
            if "kind" not in row or "observation" not in row:
                continue
            seen = row["observation"] or {}
            view = {"player": keep(seen.get("player", {}), "player"), "known_technologies": seen.get("known_technologies", {})}
            view.update({k: seen[k] for k in ("turn", "expansion_sites") if seen.get(k) is not None})
            for group, kind in (("cities", "city"), ("units", "unit")):
                if group in seen:
                    view[group] = [keep(entry, kind) for entry in seen[group]]
            options = [{**keep(o, "option"), "metadata": keep(o.get("metadata", {}), "option")} for o in row["options"]]
            yield {"kind": row["kind"], "owner": row["owner"], "random_index": row["random_index"], "options": options,
                   "observation": view}


def invented(script, fields, count, seed):
    """Decisions that use every field and every name in the Lua scripts."""
    pick = random.Random(seed)
    names = sorted(set(re.findall(r"\b[A-Z][A-Z0-9_]{3,}\b", "".join(p.read_text() for p in script.parent.glob("*.lua")))) | {"PASS", "BACK", "MOVE", "HEAL", "SKIP", "nothing"})
    names += [name.lower() for name in names[::7]] + ["found_city", "votes", "UNITOPERATION_MAKE_TRADE_ROUTE", "UNITCOMMAND_PROMOTE"]
    whole = {"actor", "value", "x", "y", "origin_x", "origin_y", "city_id", "id", "city_owner", "source_city_id", "target_hash"}
    truths = subprocess.run(["grep", "-hoE", "^ *bool .*;", ROOT / "harness/policies/Decision.hpp"], text=True, capture_output=True).stdout
    truths = set(re.findall(r"(\w+) = ", truths))

    def value(field):
        if field in truths:
            return pick.random() < 0.6
        if field in WORDS:
            return pick.choice(WORDS[field])
        if field in ("name", "type") or field.endswith("_name"):
            group = {"type": "UNIT_", "governor_name": "GOVERNOR_THE", "government_name": "GOVERNMENT_",
                     "current_government_name": "GOVERNMENT_"}.get(field, "")
            return pick.choice([name for name in names if name.startswith(group)])
        if field in whole:
            return pick.randrange(4)
        if field == "threat":
            return pick.choice([0, 0.25, 0.65, 0.75, 1.5])
        if field == "health":
            return pick.choice([0, 20, 40, 60, 100])
        return pick.choice([-20, -3, -1, 0, 1, 2, 3, 5.2, 8, 40, 200, 700, 1500])

    def entry(kind, chance):
        return {field: value(field) for field in sorted(fields[kind]) if pick.random() < chance and field != "buildings"}

    for _ in range(count):
        kind = pick.choice(KINDS)
        options = []
        for _ in range(pick.randrange(1, 9)):
            option = {**entry("option", pick.choice([0.1, 0.5])), "name": value("name")}
            option.setdefault("actor", pick.randrange(4))
            if kind == "congress":
                option.setdefault("value", pick.randrange(4))
            # The game describes choices in metadata, and resolutions only there.
            described = ("resolution_name", "target_hash")
            option["metadata"] = {k: v for k, v in entry("option", 0.2).items() if k not in ("name", *described)} if pick.random() < 0.3 else {}
            option["metadata"].update({k: option.pop(k) for k in described if k in option})
            options.append(option)
        view = {"player": entry("player", 0.5)}
        if pick.random() < 0.3:
            view["player"].pop("city_count", None)
        if pick.random() < 0.8:
            view["turn"] = pick.choice([1, 2, 109, 110, 300])
        if pick.random() < 0.2:
            view["expansion_sites"] = pick.randrange(-1, 3)
        if pick.random() < 0.8:
            view["known_technologies"] = {name: True for name in ("TECH_ROCKETRY", "TECH_MINING") if pick.random() < 0.3}
        if pick.random() < 0.8:
            view["cities"] = [{**entry("city", 0.7), "buildings": {name: True for name in pick.sample(names, 20)}}
                              for _ in range(pick.randrange(8))]
        if pick.random() < 0.8:
            view["units"] = [entry("unit", 0.7) for _ in range(pick.randrange(8))]
        yield {"kind": kind, "owner": pick.randrange(2), "random_index": pick.randrange(len(options)) + 1, "options": options,
               "observation": view}


def text(decision):
    def add(entry):
        for field, value in entry.items():
            if isinstance(value, dict):
                lines.extend(f"{field}\t{name}" for name, held in value.items() if held)
            else:
                lines.append(f"{field}\t{int(value) if isinstance(value, bool) else value!r}" if not isinstance(value, str)
                             else f"{field}\t{value}")

    seen = decision["observation"]
    lines = ["decision", f"kind\t{decision['kind']}", f"owner\t{decision['owner']}", f"random\t{decision['random_index']}", "world"]
    add({k: seen[k] for k in ("turn", "expansion_sites", "known_technologies") if k in seen})
    lines.append("player")
    add(seen["player"])
    for group, kind in (("cities", "city"), ("units", "unit")):
        if group in seen:
            lines.append(group)
            for entry in seen[group]:
                lines.append(kind)
                add(entry)
    for option in decision["options"]:
        lines.append("option")
        add({**option.get("metadata", {}), **{k: v for k, v in option.items() if k != "metadata"}})
    return "\n".join([*lines, "choose\n"])


def main():
    # A folder of its own, so that several can run at once.
    with tempfile.TemporaryDirectory() as folder:
        raise SystemExit(compare(Path(folder) / "replay"))


def compare(program):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("policy", choices=["science", "peaceful", "settle", "random"])
    parser.add_argument("recordings", type=Path, nargs="*", help="decisions.jsonl files; none makes decisions up")
    parser.add_argument("--arena", type=Path, default=ROOT.parent / "c6-arena")
    parser.add_argument("--count", type=int, default=20000, help="decisions to make up")
    parser.add_argument("--seed", type=int, default=1)
    args = parser.parse_args()
    sys.path.insert(0, str(args.arena))
    from c6_arena.policy import LuaPolicy

    fields = build(program)
    script = args.arena / f"policies/{args.policy}.lua"
    failed = False
    for source in args.recordings or [None]:
        decisions = recorded(source, fields) if source else invented(script, fields, args.count, args.seed)
        asked = (program.parent / "asked.txt")
        kinds, answers, given = {}, [], []
        with asked.open("w") as output, LuaPolicy(script) as policy:
            for decision in decisions:
                output.write(text(decision))
                answer = policy.choose(decision)
                answers.append(f"{answer['selected']}\t{answer['reason']}")
                kinds[decision["kind"]] = kinds.get(decision["kind"], 0) + 1
                given.append(decision["kind"])
        with asked.open() as questions:
            ours = subprocess.run([program, args.policy], stdin=questions, text=True, capture_output=True)
        lines = ours.stdout.splitlines()
        different = [i for i, (a, b) in enumerate(zip(answers, lines)) if a != b]
        print(f"{source or 'made up'}: {len(answers)} decisions of {len(kinds)} kinds, {len(lines)} answered, {len(different)} differ")
        for i in different[:5]:
            print(f"  {i} {given[i]}: Lua {answers[i]!r}, C++ {lines[i]!r}")
        if ours.returncode:
            print(ours.stderr[-500:])
        failed |= bool(different) or len(lines) != len(answers)
    return failed


if __name__ == "__main__":
    main()
