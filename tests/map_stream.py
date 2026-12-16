"""Check Linux map bodies and their live gameplay views offline."""

import argparse
import hashlib
import json
from pathlib import Path
import runpy
import struct
import subprocess


def benchmark_slots(root, roster):
    import re
    import zlib
    # XP2 stores the player configuration separately from the Game v22 body.
    # Read only the keyed scalar values from this pinned stock save. The
    # player ID differs from the team for the Free Cities and barbarians.
    path = root.parent / "c6-assets-linux/Base/assets/benchmark/saves/xp2benchmark.civ6save"
    save = path.read_bytes()
    if hashlib.sha256(save).hexdigest() != "a328d643201cb11ba226eee46c782f85b0df36b2a7a4e1a32372da8abe9cddb8":
        raise ValueError("unexpected benchmark configuration")

    def key(name):
        return struct.pack("<I", zlib.crc32(name.encode()) ^ 0xffffffff)

    entries = [m.start() for m in re.finditer(re.escape(key("PLAYER_ID")), save)]
    slots = {}
    # The first configuration map contains all 64 slots. Each configured
    # player starts with TEAM directly before PLAYER_ID.
    for start, stop in zip(entries[:64], entries[1:65]):
        row = save[start:stop]
        player, = struct.unpack_from("<I", row, 16)
        if player not in roster:
            continue
        if player in slots or save[start-20:start-16] != key("TEAM"):
            raise ValueError("unexpected configuration player")
        team, = struct.unpack_from("<I", save, start-4)

        def integer(name):
            pos = row.index(key(name))
            return struct.unpack_from("<I", row, pos + 16)[0]

        leader = integer("LEADER_TYPE_ID") if key("LEADER_TYPE_ID") in row else 0
        slots[player] = (integer("SLOT_STATUS"), integer("CIVILIZATION_TYPE_ID"), leader,
                         integer("CIVILIZATION_LEVEL_TYPE_ID"), team, integer("HANDICAP_TYPE_ID"))
    if slots.keys() != set(roster):
        raise ValueError("incomplete configuration")
    return [value for player in roster for value in slots[player]]


def participant_pool(data):
    # Preserve the original row bytes and pooled IDs. Trade and world
    # records beyond this participant boundary are checked independently.
    rows_by_guid = runpy.run_path(str(Path(__file__).with_name("effect_pool.py")))["ROWS"]
    start = 73314265
    assert struct.unpack_from("<I12sBI", data, start) == (12, b"GAME_EFFECTS", 4, 10211)
    pos = start + 21
    selected = []
    for _ in range(10211):
        guid = data[pos+6:pos+22]
        name, _, layout, _ = rows_by_guid[guid.hex()]
        stop = pos + 26 + struct.calcsize("<" + layout)
        if name in ("Player", "Unit", "City", "District", "Governor"):
            selected.append(data[pos:stop])
        pos = stop
    assert pos == 73741108 and len(selected) == 8815
    pool = data[start:start+17] + struct.pack("<I", len(selected)) + b"".join(selected)
    return pool


def before_strategy_fixups(catalog, players, roster, expected):
    """Undo only the Q8 list additions that VictoryStrategy replays on post-load."""
    import sqlite3
    import zlib

    with sqlite3.connect(f"file:{catalog}?immutable=1", uri=True) as db:
        def hashes(table):
            return {name: zlib.crc32(name.encode()) ^ 0xffffffff
                    for name, *_ in db.execute(f"SELECT * FROM {table} ORDER BY rowid")}

        strategies = hashes("Strategies")
        yields = hashes("Yields")
        pseudo = hashes("PseudoYields")
        bonuses = list(db.execute("""
            SELECT StrategyType, Item, Value, i.MinDifficulty, i.MaxDifficulty
            FROM Strategy_Priorities JOIN AiLists USING(ListType)
            JOIN AiFavoredItems i USING(ListType) WHERE System='PseudoYields'
        """))
    if any(lo or hi for _, _, _, lo, hi in bonuses):
        raise ValueError("unexpected difficulty-dependent priority")

    changed = {}
    for player, owner in zip(players, roster, strict=True):
        # VictoryStrategy v4 precedes GrandStrategic's two pseudo-yield
        # tables. Locate it by owner and confirm every indexed key in order.
        header = struct.pack("<4I", 4, owner, len(strategies), next(iter(strategies.values())))
        start, end = player["start"], player["end"]
        pos = expected.index(header, start, end)
        if expected.count(header, start, end) != 1:
            raise ValueError("ambiguous strategy record")
        pos += 8

        def indexed(keys, width):
            nonlocal pos
            if struct.unpack_from("<I", expected, pos)[0] != len(keys):
                raise ValueError("unexpected indexed strategy count")
            pos += 4
            values = {}
            for name, key in keys.items():
                if struct.unpack_from("<I", expected, pos)[0] != key:
                    raise ValueError("unexpected strategy key")
                values[name] = pos + 4
                pos += 4 + width
            return values

        active = indexed(strategies, 1)
        for width in (1, 1, 1, 4):
            indexed(strategies, width)
        indexed(yields, 4)
        indexed(yields, 4)
        boosts = indexed(pseudo, 4)
        indexed(pseudo, 4)
        if pos > end:
            raise ValueError("strategic tables outside player")
        for strategy, item, percentage, _, _ in bonuses:
            if expected[active[strategy]]:
                at = boosts[item]
                value, = struct.unpack_from("<i", expected, at)
                # XP2 truncates each list contribution before addition.
                struct.pack_into("<i", expected, at, value - int(percentage * 256 / 100))
                changed.setdefault(owner, set()).add(item)
    if set(changed) != set(range(17)):
        raise ValueError("unexpected players with strategy priorities")


def player_prefix(root, game_check, metadata, data):
    import gzip
    import sqlite3
    import zlib

    fixture = json.loads((root / "evidence/linux/city-wire.json").read_text())["fixtures"][0]
    owners = root / "artifacts/linux-save-normalization/checkpoint-203-owners/trace-benchmark-1.jsonl.gz"
    trace = gzip.decompress(owners.read_bytes())
    if hashlib.sha256(trace).hexdigest() != fixture["trace_sha256"]:
        raise ValueError("unexpected player trace")
    players, controls, planners, cultures, cities, units = [], [], [], [], [], []
    evaluations = {}
    for line in trace.splitlines():
        if (b'"owner":"GameCore::Player::Instance"' not in line and
                b'"owner":"GameCore::AI::Control::Manager"' not in line and
                b'"owner":"GameCore::AI::Planning::Manager"' not in line and
                b'"owner":"GameCore::AI::CultureAi"' not in line and
                b'"owner":"GameCore::AI::CityPlotEvaluation"' not in line and
                b'"owner":"GameCore::Player::Units"' not in line and
                b'"owner":"GameCore::Player::Cities"' not in line):
            continue
        row = json.loads(line)
        if row["event"] == "owner" and row["save"] == 1:
            if row["owner"].endswith("Instance"):
                players.append(row)
            elif row["owner"].endswith("Control::Manager"):
                controls.append(row)
            elif row["owner"].endswith("CultureAi"):
                cultures.append(row)
            elif row["owner"].endswith("CityPlotEvaluation"):
                evaluations.setdefault(row["parent"], []).append(row)
            elif row["owner"].endswith("Cities"):
                cities.append(row)
            elif row["owner"].endswith("Units"):
                units.append(row)
            else:
                planners.append(row)
    if len(players) != 43 or not controls or controls[0]["parent"] != players[0]["call"]:
        raise ValueError("unexpected player owners")
    if struct.unpack_from("<BB", data, players[0]["start"] + 76) != (1, 1):
        raise ValueError("expected a living participant in the first player slot")
    end = controls[0]["end"]
    if (controls[0]["start"], end) != (5215161, 5220145):
        raise ValueError("unexpected first Control boundaries")
    # The trace names Planning but omits the intervening InfluenceMap.
    planning = planners[0]
    if (planning["parent"] != players[0]["call"] or
            (planning["start"], planning["end"]) != (5234149, 5234157) or
            struct.unpack_from("<II", data, end) != (2, 6996) or
            struct.unpack_from("<III", data, end + 8 + 6996 * 2) != (0, 1, 0)):
        raise ValueError("unexpected player zero influence and planning boundaries")
    # CityManager is untraced. Its two direct siblings bound the pool.
    if not len(players) == len(controls) == len(planners) == len(cultures) == len(cities):
        raise ValueError("missing city manager boundaries")
    for player, control, plan, culture, city in zip(players, controls, planners, cultures, cities):
        if any(row["parent"] != player["call"] for row in (control, plan, culture, city)):
            raise ValueError("mismatched player children")
    end = cultures[0]["start"]
    if end != 6089422 or struct.unpack_from("<6I", data, planning["end"]) != (2, 0, 65537, 16, 16, 11):
        raise ValueError("unexpected first city pool")
    end = cultures[0]["end"]
    if (end != 6191673 or struct.unpack_from("<II", data, cultures[0]["start"]) != (15, 0) or
            struct.unpack_from("<II", data, end) != (18, 0)):
        raise ValueError("unexpected first culture AI boundaries")
    end = players[0]["end"]
    if (end != 7249502 or players[1]["start"] != end + 4 or
            struct.unpack_from("<III", data, end) != (1, 47, 1)):
        raise ValueError("unexpected end of player zero or player one header")
    for index, row in enumerate(players):
        pos = row["start"]
        if (index and pos != players[index-1]["end"] + 4 or
                struct.unpack_from("<II", data, pos - 4) != (struct.unpack_from("<I", data, pos + 4)[0], 47)):
            raise ValueError("noncontiguous player record")
    if players[-1]["end"] != 70566134:
        raise ValueError("unexpected player manager boundary")
    global_ai = [json.loads(line) for line in trace.splitlines() if b'"owner":"GameCore::AI::GlobalAi"' in line]
    end = global_ai[0]["end"]
    if global_ai[0]["start"] != players[-1]["end"] or end != 70934595:
        raise ValueError("unexpected GlobalAi span")
    chain = ("Barbarian::Manager", "FreeCities::Manager", "Random", "Trade::Manager", "Game::GreatPeople",
             "Quests::Manager", "Emergency::Manager", "Game::Climate::Manager", "Game::RandomEvents",
             "Game::NationalParks", "Game::Stats", "Game::History::Manager", "Game::Eras", "Game::Archaeology",
             "ObjectPairing::Manager", "Game::DiplomaticRelations", "Game::Gossip::Manager", "Game::NameManager",
             "Congress::Manager", "Game::Fallout::Manager", "Game::SecretSocietyManager", "Game::HeroesManager",
             "Game::Economic::Manager", "Game::Culture", "Game::Techs")
    direct = {}
    for line in trace.splitlines():
        if b'"parent":1,' in line:
            row = json.loads(line)
            if row["event"] == "owner" and row["save"] == 1:
                direct[row["owner"]] = row
    for name in chain:
        record = direct["GameCore::" + name]
        if record["start"] != end:
            raise ValueError(f"unexpected {name} boundary")
        end = record["end"]
    if end != 73314260 or struct.unpack_from("<IB", data, end) != (0, 0):
        raise ValueError("unexpected game properties or pause state")
    end += struct.calcsize("<IB")
    prefix = data[:end]
    if hashlib.sha256(data).hexdigest() != fixture["stream_sha256"]:
        raise ValueError("placement archive differs from owner trace")
    roster = [struct.unpack_from("<I", data, player["start"] + 4)[0] for player in players]
    payload = bytearray(metadata)

    def rows(keys):
        payload.extend(struct.pack(f"<I{len(keys)}I", len(keys), *keys))

    pool = participant_pool(data)
    payload.extend(struct.pack("<I", len(pool)) + pool)
    rows(roster)
    catalog = root / "artifacts/linux-international-trade-completion/native-1/rules/gameplay.sqlite"
    if hashlib.sha256(catalog.read_bytes()).hexdigest() != "c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e":
        raise ValueError("unexpected gameplay catalog")
    with sqlite3.connect(f"file:{catalog}?immutable=1", uri=True) as db:
        for table in ("Difficulties", "GoodyHuts", "GovernmentBonusNames", "MinorCivBonuses", "Resolutions",
                      "Units", "Buildings", "Districts", "Projects", "Features", "Terrains", "Resources",
                      "Yields", "Improvements", "Religions", "Beliefs", "Eras", "GreatPersonClasses",
                      "GreatPersonIndividuals", "Happinesses", "LoyaltyLevels", "Continents",
                      "DiplomaticActions", "DiplomaticVisibilitySources", "Civilizations", "UnitAbilities",
                      "UnitPromotionClasses", "Technologies", "Civics", "Governments", "Policies",
                      "GovernmentTiers", "UnitPromotions", "UnitOperations", "Governors",
                      "GovernorPromotions", "HeroClasses", "Agendas", "RandomEvents"):
            rows([zlib.crc32(row[0].encode()) ^ 0xffffffff
                  for row in db.execute(f"SELECT * FROM {table} ORDER BY rowid")])
        rows(benchmark_slots(root, roster))
        domains = {"DOMAIN_SEA": 0, "DOMAIN_AIR": 1, "DOMAIN_LAND": 2}
        rows([domains[d] for d, in db.execute("SELECT Domain FROM Units ORDER BY rowid")])
    payload.extend(struct.pack("<I", len(prefix)) + prefix)
    digest = json.loads((root / "evidence/linux/city-wire.json").read_text())["fixtures"][1]["stream_sha256"]
    captured = gzip.decompress((root / f"artifacts/linux-game-load/canonical/{digest}.bin.gz").read_bytes())
    trade = direct["GameCore::Trade::Manager"]
    trade_start, trade_stop = trade["start"], trade["end"]
    if (hashlib.sha256(captured).hexdigest() != digest or data[:trade_start] != captured[:trade_start] or
            data[trade_stop:end] != captured[trade_stop:end]):
        raise ValueError("unexpected stock differences outside Trade")
    payload.extend(struct.pack("<I", end) + captured[:end])
    output = subprocess.check_output([game_check, "--player-prefix", catalog], input=payload)

    # Check all live manager views against archived counts. These are
    # observations from the reader and are never supplied to the game.
    observed = bytearray()
    for player, city, unit in zip(players, cities, units, strict=True):
        if unit["parent"] != player["call"]:
            raise ValueError("mismatched unit owner")
        observed.extend(data[player["start"]+4:player["start"]+8])
        observed.extend(data[player["start"]+76:player["start"]+78])
        for row in (city, unit):
            observed.extend(data[row["start"]+16:row["start"]+20])
    if not output.startswith(observed):
        raise ValueError("player ID, alive flags or city/unit counts differ")
    output = output[len(observed):]

    # Independently locate the two bool fields in each traced v1 evaluator.
    # XP2 leaves these bytes untouched on some paths. Only noncanonical
    # values may change, and they must become exactly 1 in the C++ output.
    expected = bytearray(prefix)
    # Emergency 40 stores 14 m_InviteesLooked bytes. XP2 tests nonzero.
    flags = range(71528281, 71528295)
    if [i for i, pos in enumerate(flags) if data[pos] > 1] != [0, 1, 2, 3, 4, 8, 9, 10, 11, 12]:
        raise ValueError("unexpected invitee flags")
    for pos in flags:
        expected[pos] = int(data[pos] != 0)
    district_flags = wonder_flags = first_flags = 0
    for plan, culture in zip(planners, cultures):
        start, stop = plan["end"], culture["start"]
        plot_rows = evaluations.get(plan["parent"], [])
        count, = struct.unpack_from("<I", data, start + 20)
        if len(plot_rows) != count * 37:
            raise ValueError("unexpected city evaluator count")
        for row in plot_rows:
            pos = row["start"]
            version, index = struct.unpack_from("<Ii", data, pos)
            if not (start <= pos < row["end"] <= stop and row["end"] - pos == 69 and version == 1):
                raise ValueError("unexpected city evaluator layout")
            base = pos
            # Version, index and PlotCoord precede m_evaluateWonders.
            if data[pos + 16] > 1:
                if index != -1:
                    raise ValueError("noncanonical wonder flag on a mapped plot")
                expected[base + 16] = 1
                wonder_flags += 1
            # HasDistrict is second in the final twelve flags.
            if data[pos + 58] > 1:
                expected[base + 58] = 1
                district_flags += 1
                first_flags += int(plan is planning)
    if (first_flags, district_flags, wonder_flags) != (52, 1067, 60):
        raise ValueError("unexpected city flag counts or pool span")
    # Rebuilding the Trade hash tables changes iteration order. The second
    # stock capture is the native reload. The C++ check reads both captures
    # through Context and compares every edge by ID.
    expected[trade_start:trade_stop] = captured[trade_start:trade_stop]
    if output[end:] != expected[:trade_start]:
        raise ValueError("player AI fixup output differs from the stock reload")
    output = output[:end]
    before_strategy_fixups(catalog, players, roster, expected)
    if output != expected:
        pos = next((i for i, (a, b) in enumerate(zip(output, expected)) if a != b), min(len(output), len(expected)))
        raise ValueError(f"Context differs at {pos}, wrote {len(output)} of {len(expected)}")
    print(f"Checked {end} bytes through pause with {district_flags} normalized "
          f"district flags and {wonder_flags} normalized wonder flags and 10 normalized emergency flags")


def compare(check, reader, data, label, game_check=None, root=None):
    start = reader.pos
    state = reader.map()
    assert reader.pos == reader.end
    blocks = {r["name"]: data[r["start"]:r["end"]] for r in reader.ranges}
    header = state["header"]
    plots = state["plots"]
    metadata = bytearray()

    def words(values):
        metadata.extend(struct.pack(f"<{len(values)}I", *values))

    def rows(values):
        values = list(values)
        words([len(values), *values])

    # Use dense, synthetic definition indices for observed hashes. Resource
    # arrays serialize in collection order, which the map header supplies.
    def hashes(values):
        rows(sorted(set(values) - {0xFFFFFFFF}))

    rows([header["size_hash"]])
    hashes([c["type_hash"] for c in state["continents"]] + [p["continent_hash"] for p in plots])
    hashes(p["city"]["wonder"] for p in plots if p["city"])
    components = {c["name"]: c["value"] for c in state["components"]}
    feature = components["Feature"]
    terrain = components["Terrain"]
    river = components["River"]
    territories = components["Territories"]
    sites = territories["territories"]["entries"]
    hashes([p["terrain_hash"] for p in plots] +
           [r["starting_terrain_hash"] for r in terrain["coastal_lowlands"]])
    if sites:
        rows(h for h, _ in sites[0][1]["feature_counts"])
    else:
        hashes([p["feature_hash"] for p in plots] + [s["feature_hash"] for s in feature["natural_wonders"]])
    rows(h for h, _ in header["resources"])
    area = state["areas"]["entries"][0][1]
    rows(h for h, _ in area["improvements"])
    rows(h for h, _ in area["yields"][0])
    visibility = dict(state["visibility"])
    rows(visibility)
    hashes(v["name_hash"] for v in feature["volcanoes"])
    hashes(r["name_hash"] for r in river["rivers"])
    hashes(i["random_event_hash"] for i in feature["ice"])
    hashes(r["lowland_hash"] for r in terrain["coastal_lowlands"])
    hashes(r["type_hash"] for r in terrain["deserts"])
    hashes(r["type_hash"] for r in terrain["mountain_ranges"])
    hashes(row["terrain_class_hash"] for _, row in sites)
    if game_check:
        prefix = data[:reader.end]
        result = subprocess.run([game_check, "--map-prefix"], input=metadata + prefix + b"!",
                                stdout=subprocess.PIPE, check=True)
        if result.stdout != prefix:
            raise ValueError(f"{label} Context through Map differs")
        print(f"{label} matched {reader.end} bytes from Context through Map")
        player_prefix(root, game_check, metadata, data)
    expected = bytearray(data[start:reader.end])
    counts = [0] * len(plots)
    for layer in state["units"]["layers"]:
        for plot, stack in layer["cells"]:
            counts[plot] += len(stack)
    centers = {v["plot"] for v in feature["volcanoes"]}
    centers.update(i for wonder in feature["natural_wonders"] for i in wonder["plots"])
    water = river["plot_rivers"]
    for i, count in enumerate(counts):
        index = water["indices"][i] if water["indices"] else -1
        ids = water["values"][index] if index >= 0 else water["default"]
        expected += struct.pack("<iBII", count, i in centers, len(ids), territories["plot_territories"][i])
    # Match the live post-load lookups independently from the serialized
    # explicit sight and recipient lists. Each grant contributes once.
    combined = {player: [0] * len(plots) for player in visibility}
    for player, view in visibility.items():
        own = next(layer["values"] for layer in view["layers"] if layer["id"] == 0x11351026)
        grants, blockers = map(dict, view["shared"])
        for recipient in grants:
            if recipient == player or recipient not in blockers:
                combined[recipient] = [a + b for a, b in zip(combined[recipient], own)]
    for player, view in visibility.items():
        expected += struct.pack("<i", player)
        for revealed, count in zip(view["revealed"], combined[player]):
            expected += struct.pack("<Bh", revealed, count)
    for plot in plots:
        city = plot["city"]
        fields = (city["owner"], city["owning"], city["working"]) if city else (-1, 0xFFFFFFFF, 0xFFFFFFFF)
        expected += struct.pack("<bII", *fields)
    result = subprocess.run([check, "--archive"], input=metadata + data[start:reader.end] + b"!",
                            stdout=subprocess.PIPE, check=True)
    if result.stdout != expected:
        offset = next((i for i, (a, b) in enumerate(zip(result.stdout, expected)) if a != b),
                      min(len(result.stdout), len(expected)))
        raise ValueError(f"{label} differs at byte {offset}")
    print(f"{label} matched {len(visibility)} visibility instances ({len(blocks['visibility'])} bytes), "
          f"{len(state['areas']['entries'])} areas, "
          f"{len(state['landmasses']['entries'])} landmasses, "
          f"{len(state['regions']['regions']['entries'])} regions, "
          f"{len(state['regions']['chokepoints']['entries'])} chokepoints, "
          f"{len(state['features']['entries'])} layouts, {len(plots)} plots, {sum(bool(p['city']) for p in plots)} city attributes, "
          f"{len(blocks['plots'])} plot bytes, {sum(counts)} units, {len(components)} components, "
          f"{reader.end - start} map bytes")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("research", type=Path)
    parser.add_argument("--check", type=Path, default=Path("target/cpp/check_map_stream"))
    parser.add_argument("--game-check", type=Path, help="also exercise the placement Context through pause")
    args = parser.parse_args()
    root = args.research
    reader = runpy.run_path(str(root / "tools/linux/map_state_audit.py"))["Reader"]
    trace = json.loads((root / "evidence/linux/map-state.json").read_text())["streams"][0]
    placement = (root / "artifacts/linux-placement-metadata/native-1/save.bin").read_bytes()
    if hashlib.sha256(placement).hexdigest() != "ff31f4c543e073e13080f456eb9698467c06a13509570558fb3ba5b31e89d884":
        raise ValueError("unexpected placement save")
    compare(args.check, reader(placement, trace["start"], trace["end"]), placement, "placement", args.game_check, root)
    folder = root / "artifacts/linux-small-city-plot-purchase/native-small-city-plot-purchase-2/action"
    for name, digest in [
        ("before", "e686c42dcaa7f9140ddcbe50375af3715f94e270aaa894bb0620580a394cd61c"),
        ("after", "66e150bafd45d765f447ae9ce412d7d7dc32cc07e8f3816599b9966e0b245770"),
        ("city-plot-purchase-completed", "172ca74bdae245e8143fd455a3f9747b043f02e27a040eaa9a75082822dbe0cc"),
    ]:
        data = (folder / f"{name}-map--1-0.bin").read_bytes()
        if hashlib.sha256(data).hexdigest() != digest:
            raise ValueError(f"unexpected {name} map")
        compare(args.check, reader(data), data, name)


if __name__ == "__main__":
    main()
