#!/usr/bin/env python3
"""Offline scope analysis of the supplied Linux XP2 image and two sampled workloads.

No game process or build integration. Rules are opened read-only. All derived
tables stay under target/inventory. See docs/inventory.md for the evidence levels and blind spots.
"""
import bisect
import csv
import hashlib
import json
import os
import re
import subprocess
from collections import Counter, defaultdict, deque
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "target/inventory"
ASSETS = ROOT.parent / "c6-assets-linux"
IMAGE = ASSETS / "libGameCore_XP2.so"
ARENA = ROOT.parent / "c6-native-arena/artifacts"
MODULE = "a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa"
PROFILES = {
    "accepted-inline-stack-perf-100r": "770887a6274af983ddcc3b6459ad859d6aa5f6e02ca2d174b44d39e22a387324",
    "current-stack-perf-record-95r-seed1": "eea7b874ed53dd622fa287f054b0dc4c8b0c1962f1cb530d26c115595c338f8b",
}

# Gameplay boundaries selected by role. Include all overloads, excluding lambda bodies.
ROOTS = {
    "setup": {
        "Game::Initializer": "ValidateConfiguration ResolveScriptedValues ResolveRandomValues InitializeNewGame InitializePlayersFromStartPositions InitializeVictoryConditions",
        "XP2::Game::Instance": "InitializeComponents RegisterComponents CreateMap CreatePlayerManager",
        "XP2::Unit::Commands::Manager": "RegisterCommands",
        "Messages::Manager": "Initialize",
        "Player::Operations::Manager": "Initialize",
    },
    "decisions": {
        "Reporting::Notification::Manager": "GetEndTurnBlocking FindEndTurnBlocking HasEndTurnBlocking",
        "Reporting::Notification::Instance": "GetEndTurnBlocking",
        "Reporting::Notification::FillCivicSlot": "IsExpired",
        "Player::Processor": "UpdateEndTurnBlockingState SetEndTurnBlockingState",
        "Player::Cities": "CheckUnhandledCityDecisions",
        "Diplomacy::Manager": "HasPendingActions HasPendingDeal HasPendingSessionStatements",
        "Game::Eras": "GetPlayerCommemorateChoices",
        "Congress::Manager": "GetResolutionsToVoteOn GetDiscussionsToVoteOn",
    },
    "validation": {
        "Unit::Operations::Manager": "CanStart",
        "Unit::Commands::Manager": "CanStart GetResults",
        "City::Operations::Manager": "CanStart",
        "City::Commands::Manager": "CanStart",
        "Player::Operations::Manager": "CanStart",
        "Player::Culture": "CanProgress CanChangeGovernment",
        "Player::Techs": "CanResearch",
        "City::BuildQueue": "CanConstruct CanTrain CanAdvance CanZone CanProduce",
        "Diplomacy::Manager": "ValidatePending",
    },
    "execution": {
        "Messages::Manager": "ProcessMessages ReceiveMessage",
        "Unit::Operations::Manager": "Add Start Continue Activate",
        "Unit::Commands::Manager": "Start Execute",
        "City::Operations::Manager": "Add",
        "City::Commands::Manager": "Start",
        "Player::Operations::Manager": "Process",
        "Diplomacy::Manager": "ProcessPending ProcessStatement",
        "Congress::Manager": "SubmitDiscussionDecision SubmitResolutionVotes SubmitVotes",
        "Game::Eras": "Commemorate",
        "Rules::Combat::Instance": "CalculateDamage",
    },
    "turn": {
        "Game::Instance": "Update",
        "Game::Processor": "BeginTurn EndTurn Update IsNewTurn ActivateNextPlayer ActivatePlayersAtTurnStart",
        "Player::Processor": "Update SetTurnComplete SetGameTurnComplete RequestTurnUnready SetTurnActive",
        "Phase::Processor": "ActivateNextTurnPhase BeginTurn EndTurn",
        "Player::TurnManager": "DoBeginTurn DoEndTurn DoTurnActivate DoTurn DoTurnDeactivate DoSetTurnComplete",
        "City::Growth": "DoCityGrowth",
        "City::BuildQueue": "DoBuilds",
        "Random": "Get",
    },
    "state": {
        "Random": "Initialize Reset Reseed GetSeed GetCallCount GetResetCount Lock Unlock SetSynchronous Random operator= operator==",
        "ScopedRandom": "ScopedRandom Get GetSeed Reset",
        "PlotCoord": "PlotCoord SetInvalid",
    },
    "snapshot": {"Random": "Read Write"},
    "npc": {
        "Barbarian::Manager": "Initialize DoTurnActivate CreateCamps",
        "FreeCities::Manager": "DoTurnActivate InitializeSignals",
        "Barbarian::Instance": "OnTurnActivate",
    },
    "queries": {
        "Game::Instance": "GetCurrentGameTurn GetCurrentTurnPhase GetCurrentTurnSegment",
        "Player::Instance": "IsAlive IsTurnActive GetTeam",
        "Player::Treasury": "GetGoldBalance",
        "Player::Culture": "GetCulturalProgress GetProgressingCivic GetTurnsLeft GetTurnsLeftOnCurrentCivic GetCultureYield GetCultureCost HasCivic",
        "Player::Techs": "GetResearchProgress GetResearchingTech GetTurnsLeft GetScienceYield GetResearchCost HasTech",
        "Map::Instance": "GetPlot",
        "Map::Player::Visibility::Instance": "IsVisible IsRevealed",
        "City::Instance": "CalculateYield GetPopulation",
        "City::Growth": "GetFood GetTurnsUntilGrowth GetFoodSurplus GetTurnsUntilStarvation GetHousing GetAmenities GetAmenitiesNeeded GetHappiness",
        "Map": "GetPlotDistance GetAdjacentPlotCoord",
        "Map::IInstance": "GetPlotDistance GetAdjacentPlotLocation",
        "Map::Hexspace": "Distance PlotXToX XToPlotX",
        "PlotCoord": "IsValid",
        "Player::Processor": "IsTurnComplete IsGameTurnComplete IsTurnActiveAndUpdated NeedsTurnActivate NeedsTurnActivateUpdate NeedsSimultaneousActivate NeedsSequentialActivate PreviouslyActiveThisTurn",
        "Game::Processor": "GetPlayersToProcess GetPlayersToDeactivate IsTurnProcessing NeedsTurnAdvance",
        "Phase::Processor": "GetCurrentPhase GetCurrentTurnSegment IsAllowStrategicCommands IsAllowTacticalCommands IsAllowTurnUnready",
        "City::BuildQueue": "GetProgress GetTurnsLeft GetPercentComplete",
        "Unit::Instance": "GetDamage GetMovesRemaining CanMove",
        "Game::Calendar": "GetTurnMonthForGame GetTurnYearForGame GetTurnFromDate",
    },
    "victory": {
        "Game::VictoryManager": "Initialize InitializeGlobalDefeats InitializePlayer HandleTeamVictory HandlePlayerDefeat HandleGlobalDefeat RetirePlayer GetVictoryProgress GetWinningTeam GetWinningVictoryType",
    },
}


# Explicitly reviewed mechanic families. Seed only the entries missing from the
# graph so existing parent/site witnesses remain available. See docs/<topic>.md.
REVIEWED = {
    "growth": {
        "City::CulturalIdentity": "GetLoyaltyLevel",
        "City::Growth": "GetOccupationGrowthModifier",
        "Player::Initializer": "GetGrowthRate",
    },
    "turn": {
        "Game::Processor": "Initialize NeedsUpdate SetNeedsUpdate DoAutomation",
        "Player::Processor": "Initialize DoAutomation AnyNeedTurnActivate",
        "Phase::Processor": "Initialize",
        "Player::Instance": "IsSimultaneousTurns IsTurnActiveComplete",
    },
    "research": {
        "Player::Techs": ("Reset DoResearch MoreToResearch SetTech IsResearchingTech IsTechRevealed "
                          "HasBoostBeenTriggered TriggerBoost ReverseBoost GrantRandomBoostsByEra "
                          "GrantAllBoostsByEra GrantRandomBoostGoodyHut GetPercentCompleteAllTechs "
                          "GetNumTechsResearched OnPlayerTechResearched"),
        "Game::Instance": "GetRandNum",
        "Game::Techs": "GetNumTechs HasTech GetTechNode",
        "Rules::Era::Shared::Instance": "GetMaxEra",
        "Boost::Manager": "HasBoost GetBoostValue",
    },
    "production": {
        "City::BuildQueue": (
            "GetCurrentProductionKind AddProgress GetCurrentProductionBuilding GetCurrentBuildProgress "
            "GetCurrentBuildProgressRequired UpdateUnitProgress UpdateBuildingProgress UpdateDistrictProgress "
            "UpdateProjectProgress AddSalvageProgress ClearOverflow FinishProgress GetTotalDistrictBuildingModifier "
            "SetBuildingPercentComplete SetDistrictPercentComplete GetPreviousProductionTypeHash "
            "GetCurrentProductionDistrict GetCurrentProductionUnit GetCurrentProductionProject "
            "GetCurrentProductionTypeModifier AddDistrictBuildingModifier RemoveDistrictBuildingModifier "
            "HasProductionProgress CheckIfUnitFinished CheckIfBuildingFinished CheckIfDistrictFinished "
            "CheckIfProjectFinished NumEntries IsBuildingQueued DoTurnActivate"),
    },
    "treasury": {
        "City::Gold": "ChangeSiphonedGold",
        "Player::Treasury": (
            "DoTaxForGold GetGoldYield CalculateGoldYield ApplySiphonLosses GetTotalMaintenance "
            "CalculateTotalMaintenance CalculateMaintenanceFromCities CalculateUnitMaintenance "
            "CalculateWMDMaintenance CalculateGoldYieldExcludingTrade ChangeGoldDiplomaticDeal "
            "ChangeGoldBalance SetGoldBalance MultiplyGoldBalance ChangeGoldRateChange SetGoldRateChange "
            "ChangeGoldInterestPercent GetGoldRateChange GetGoldInterestPercent GetLastIncome "
            "GetLastIncomeExcludingTrade GetBankruptcyAmenities CanAffordUnit CanAffordBuilding "
            "CanAffordPlot CanAffordDistrict ApplyBankruptcyPenalties DisbandUnit"),
    },
    "movement": {
        "Unit::Manager": "RestoreMovement",
        "Unit::Instance": ("SetEligibleToHeal SetNeedsAttention GetMaxNumAttacks GetMaxMoves "
                           "GetMovementMovesRemaining MovementDisabledThisTurn GetFormationMovesRemaining "
                           "GetFormationMaxMoves ChangeMovesRemaining HasAttacked GetBaseMoves HasMoved "
                           "GetIgnoreTerrain GetIgnoreFeature FinishMoves"),
        "Player::Instance": "IsBarbarian",
        "Map": "IsAdjacentPlotCoord",
        "Map::Plot::Instance": "GetMovementCost",
        "Formation::Instance": ("UpdateAttributes SetHasMovedIntoZOC ChangeMovesRemaining CanMove "
                                "GetBaseMoves GetMaxMoves GetMovesRemaining RestoreMovement SetHasMoved "
                                "FinishMoves SyncMovesRemaining GetIgnoreCost GetIgnoreShores GetIgnoreRivers"),
        "Formation::MovementCost::Values": ("Values GetFinalCost ChangeRegularCost UpdateHardMinimumCost "
                                            "UpdateSoftMaximumCost ChangeToPlotExitCost GetToPlotExitCost"),
        "Formation::Movement": "MovementCostNoZOC ApplyMovementRules",
        "Rules::Movement::Instance": ("IsRiverCrossing IsBridgeBetweenPlots ToPlotCity ToPlotTerrain "
                                      "ToPlotFeature ToPlotImprovement AlongRoute CrossingRiver "
                                      "CrossingPortal Embarking Disembarking"),
    },
}


def require(condition, msg):
    if not condition:
        raise ValueError(msg)


def digest(path):
    with path.open("rb") as f:
        return hashlib.file_digest(f, "sha256").hexdigest()


def table(name, columns, rows):
    with (OUT / (name + ".tsv")).open("w", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(columns.split())
        w.writerows(rows)


def lines(*args, image=IMAGE):
    with subprocess.Popen([*args, image], stdout=subprocess.PIPE, text=True,
                          env=dict(os.environ, LC_ALL="C")) as p:
        yield from p.stdout
        require(p.wait() == 0, f"{args[0]} failed")


def symbols():
    aliases, sizes, vtables = defaultdict(list), {}, {}
    for row in lines("nm", "-nCS", "--defined-only"):
        fields = row.rstrip().split(maxsplit=3)
        if len(fields) != 4 or not re.fullmatch("[0-9a-f]{16}", fields[1]):
            continue
        address, size, kind, name = fields
        addr = int(address, 16)
        if kind in ("t", "T", "W", "w"):
            aliases[addr].append(name)
            sizes[addr] = max(sizes.get(addr, 0), int(size, 16))
        elif name.startswith("vtable for "):
            vtables[name[11:]] = (addr, int(size, 16))
    return aliases, sizes, vtables


def references(sizes):
    # Pinned ELF64 .plt header at 0x1dfe250. Entries follow .rela.plt order.
    relocs, plt = {}, {}
    for row in lines("readelf", "-Wr"):
        cols = row.split()
        if len(cols) < 4 or not cols[2].startswith("R_X86_64_"):
            continue
        ptr, kind, value = int(cols[0], 16), cols[2], int(cols[3], 16)
        if kind == "R_X86_64_JUMP_SLOT":
            plt[0x1dfe260 + 16 * len(plt)] = value
        elif kind in ("R_X86_64_RELATIVE", "R_X86_64_GLOB_DAT", "R_X86_64_64"):
            relocs[ptr] = value + (int(cols[6], 16) if len(cols) > 6 and cols[5] == "+" else 0)
    require(len(plt) == 0x1ba55, "unexpected PLT layout")
    for row in lines("objdump", "-d", "-j", ".plt.got", "--no-show-raw-insn"):
        if "\tjmp " in row:
            plt[int(row.split(":")[0], 16)] = relocs[int(row.split("# ")[1].split()[0], 16)]
    starts = sorted(sizes)
    edges, pointers, unresolved = defaultdict(list), defaultdict(list), defaultdict(list)
    indirect = {}
    for row in lines("objdump", "-d", "-j", ".text", "--no-show-raw-insn"):
        if not ("\tcall " in row or "\tjmp " in row or "# " in row):
            continue
        pc, instruction = row.split(":\t", 1)
        pc = int(pc, 16)
        src = starts[bisect.bisect_right(starts, pc) - 1]
        if pc >= src + sizes[src]:
            continue
        op, arg = instruction.split()[:2]
        if op not in ("call", "jmp"):
            ptr = int(instruction.split("# ")[1].split()[0], 16)
            dest = relocs.get(ptr, ptr)
            if dest in sizes:
                pointers[src].append((pc, dest))
            continue
        if arg.startswith("*"):
            indirect[pc] = src
            unresolved[src].append((pc, "indirect-" + op, arg))
            continue
        address = int(arg, 16)
        dest = plt.get(address, address)
        if op == "jmp" and src <= dest < src + sizes[src]:
            continue
        if dest in sizes:
            edges[src].append((pc, op, dest))
        else:
            unresolved[src].append((pc, "import" if dest == 0 else "unknown", hex(address)))
    return edges, pointers, relocs, indirect, unresolved


def select_roots(names, families):
    methods = defaultdict(list)
    for a, name in names.items():
        if "$_" not in name and ") const::" not in name and ")::" not in name:
            methods[name.partition("(")[0]].append(a)
    roots = {}
    for group, classes in families.items():
        for owner, selectors in classes.items():
            for selector in selectors.split():
                key = f"GameCore::{owner}::{selector}"
                require(methods[key], f"missing boundary {key}")
                for addr in methods[key]:
                    roots[addr] = group
    return roots


# Dispatch instructions and byte offsets in each handler's primary virtual table.
# Register-tail jumps use the displacement loaded earlier in the same basic block.
SLOTS = {
    "City::Commands": [(0x281b2ab, 0x18, "CanStart"), (0x281b1e2, 0x20, "Start"),
                       (0x281b1eb, 0x38, "UpdatesEndTurnBlockingState")],
    "City::Operations": [(0x282301c, 0x20, "CanStart"), (0x2822f53, 0x28, "Start")],
    "Unit::Commands": [(0x2d8b8be, 0x18, "CanStart"), (0x2d8b9de, 0x20, "GetResults"),
                       (0x2d8b79e, 0x28, "Start")],
    "Unit::Operations": [(0x2da2305, 0x18, "CanStart"), (0x2da23d3, 0x48, "Start"),
                         (0x2da1ffe, 0x28, "Update"), (0x2da1e67, 0x30, "CheckComplete"),
                         (0x2da20d0, 0x50, "TimerComplete")],
    "Player::Operations": [(0x2b56dc0, 0x10, "CanStart"), (0x2b578e1, 0x20, "Start")],
    "Messages": [(0x2d24679, 0x20, "Execute")],
    "XP2::Game::Instance": [(0x2a0c6d3, 0x30, "DoBeginTurn")],
    "XP2::Map::Instance": [(0x2d77fac, 0x160, "DoTurn")],
    "Trade::Manager": [(0x2d77fca, 0x28, "DoTurn")],
    "Game::GreatPeople": [(0x2d77fd8, 0x28, "DoTurn")],
    "Game::Fallout::Manager": [(0x2d7800d, 0x28, "DoTurn")],
    "Game::DiplomaticRelations": [(0x2d7801b, 0x28, "DoTurn")],
    "Game::Eras": [(0x2d78029, 0x28, "DoTurn")],
    "Emergency::Manager": [(0x2d78037, 0x28, "DoTurn")],
    "Congress::Manager": [(0x2d78045, 0x28, "DoTurn")],
    "Game::Economic::Manager": [(0x2d78053, 0x28, "DoTurn")],
    "City::Commands::Manager": [(0x2d211ee, 0x50, "CanStart"), (0x2d2120a, 0x58, "Start")],
    "City::Operations::Manager": [(0x2d21725, 0x58, "Add"), (0x2822f26, 0x50, "CanStart")],
    "XP2::Unit::Commands::Manager": [(0x2d286cd, 0x50, "CanStart"), (0x2d286e5, 0x60, "Start")],
    "Unit::Operations::Manager": [(0x2d28a88, 0x68, "Add"), (0x2da1c0f, 0x168, "InsertAtEnd"),
                                  (0x2da265f, 0x178, "Activate"), (0x2da27f3, 0x140, "Continue"),
                                  (0x2da2856, 0x138, "Start")],
}


def dispatch(names, edges, pointers, vtables, relocs, indirect, active, tags):
    registrations = {"GameCore::" + key: None for key in SLOTS
                     if not key.endswith(("Commands", "Operations", "Messages"))}
    for caller in (0x2d77d80, 0x2d7bed0, 0x2d23910):
        for pc, _, dest in edges[caller]:
            owner, _, method = names[dest].partition("(")[0].rpartition("::")
            if method == "Register" or (caller == 0x2d23910 and owner.endswith("::" + method)):
                registrations[owner] = pc
    for pc, dest in pointers[0x2b56990]:
        if names[dest].startswith("GameCore::Player::Operations::") and "::Create(" in names[dest]:
            registrations[names[dest].partition("(")[0].rpartition("::")[0]] = pc
    rows, handlers = [], set()
    for owner, origin in sorted(registrations.items()):
        group = owner.removeprefix("GameCore::")
        if group not in SLOTS:
            group = next((key for key in SLOTS if owner.startswith("GameCore::" + key + "::")), None)
        if not group:
            continue
        base, length = vtables[owner]
        for pc, offset, method in SLOTS[group]:
            require(offset + 16 < length and pc in indirect, f"bad site {pc:x} for {owner}")
            target = relocs[base + 16 + offset]
            require(f"::{method}(" in names[target], f"unexpected slot {names[target]}")
            if group == "Unit::Operations":
                tags[target].add("active-operation" if owner in active else "inactive-operation")
                if owner not in active:
                    continue
            edges[indirect[pc]].append((pc, "virtual", target))
            rows.append((group, owner, hex(origin) if origin else "", hex(pc), hex(base), hex(offset), hex(target), active.get(owner, "")))
            handlers.add(target)
    table("dispatch", "family class evidence_rva site vtable slot target operation_id", rows)
    return handlers, Counter(group for group, *_ in rows)


def callbacks(names, edges, pointers):
    # Address-taken targets at specific registration routines. Treat each link as a
    # candidate even when only a subset of callbacks is exercised in the samples.
    for src, refs in pointers.items():
        for pc, dst in refs:
            if names[src].endswith("::RegisterComponents()") and "::CreateComponent(" in names[dst]:
                edges[src].append((pc, "factory", dst))
            elif names[src].endswith("::InitializeSignals()") and names[dst].startswith("GameCore::"):
                edges[src].append((pc, "signal", dst))
            elif src in (0x2945f40, 0x2c0f450) and "::Movement::Path" in names[dst]:
                edges[src].append((pc, "delegate", dst))

    # A lambda's type in the function-wrapper constructor identifies its body.
    # Linking the producer to this body implies availability only, never invocation.
    bodies = {n.split("::operator()(")[0]: a for a, n in names.items()
              if "::$_" in n and "::operator()(" in n and n.startswith(("GameCore::", "GameEffects::"))}
    for src, outgoing in edges.items():
        for pc, op, dest in list(outgoing):
            if op in ("call", "jmp") and ">::function<" in names[dest]:
                key = names[dest].split(">::function<", 1)[1].split(", void>(", 1)[0]
                if key in bodies:
                    outgoing.append((pc, "callback", bodies[key]))
    require({0x2a34540, 0x2a34650} <= {a for _, _, a in edges[0x2a32420]}, "victory callbacks missing")


def scripts(names, pointers):
    bindings = {}
    for src, refs in pointers.items():
        m = re.match(r"GameCore::Lua::I(\w+)::(?:RegisterMembers|pRegister)\(", names[src])
        if not m:
            continue
        owner = m[1]
        if owner.startswith("Map") and owner not in ("Map", "MapConfiguration"):
            owner = owner[3:]
        for pc, dest in refs:
            callback = re.fullmatch(r"GameCore::Lua::I\w+::l(\w+)\(lua_State\*\)", names[dest])
            if callback:
                bindings[owner + "." + callback[1]] = (pc, dest)
    xp2 = ASSETS / "DLC/expansion2"
    manifest = xp2 / "expansion2.modinfo"
    require(re.search(r"<AddGameplayScripts[^>]*>\s*<File>Scripts/WorldCongress.lua</File>",
                      manifest.read_text()), "missing XP2 gameplay script")
    queue = deque([xp2 / "maps/pangaea.lua", xp2 / "maps/continents.lua",
                   xp2 / "scripts/worldcongress.lua"])
    hashes, rows, bound = {}, [], set()
    hashes[str(manifest.relative_to(ASSETS))] = digest(manifest)
    while queue:
        path = queue.popleft()
        key = str(path.relative_to(ASSETS))
        if key in hashes:
            continue
        hashes[key] = digest(path)
        for no, line in enumerate(path.read_text(encoding="latin-1").splitlines(), 1):
            line = line.partition("--")[0]
            for ref in re.findall(r'\binclude\s*\(?\s*"([^"]+)"', line):
                filename = ref.lower().removesuffix(".lua") + ".lua"
                options = [base / "maps/utility" / filename for base in
                           (xp2, ASSETS / "DLC/expansion1", ASSETS / "Base/assets")]
                child = next(p for p in options if p.exists())
                queue.append(child)
                rows.append((key, no, "include", str(child.relative_to(ASSETS)), "", ""))
            for event in re.findall(r"\bGameEvents\.(\w+)\.Add\(", line):
                rows.append((key, no, "event", event, "", ""))
            for method in re.findall(r"(?<!\.)\b([A-Z]\w*\.\w+)\s*\(", line):
                if method in bindings:
                    pc, target = bindings[method]
                    rows.append((key, no, "binding", method, hex(pc), hex(target)))
                    bound.add(target)
                else:
                    rows.append((key, no, "other", method, "", ""))
    table("scripts", "file line kind reference registration_site target", rows)
    return bound, {"inputs": hashes, "references": Counter(r[2] for r in rows),
                   "binding_targets": len(bound)}


FRAME = re.compile(r"\s*([a-f0-9]+) (.+)\+0x([a-f0-9]+) \(.*/libGameCore_XP2\.so\)$")


def profiles(aliases, sizes, roots):
    # Infer each mapping independently. Require an exact alias and an in-range offset.
    unique = {}
    for addr, symbols_at_addr in aliases.items():
        for name in symbols_at_addr:
            if name in unique and unique[name] != addr:
                unique[name] = None
            else:
                unique[name] = addr
    result, observed, anchored = {}, [], set()
    for profile, expected in PROFILES.items():
        path = ARENA / profile / "perf-script.txt"
        require(digest(path) == expected, f"wrong stack file {path}")
        stacks = path.read_text().strip().split("\n\n")
        votes, accepted, skip = Counter(), Counter(), Counter()
        for stack in stacks:
            for row in stack.splitlines():
                m = FRAME.match(row)
                if m and unique.get(m[2]):
                    votes[int(m[1], 16) - int(m[3], 16) - unique[m[2]]] += 1
        base, score = votes.most_common(1)[0]
        require(score > votes.total() * .99 and base % 4096 == 0, "ambiguous module mapping")
        covered = set()
        witnesses = {}
        for index, stack in enumerate(stacks, 1):
            active = False
            path = []
            for row in reversed(stack.splitlines()):
                if not row.endswith("/libGameCore_XP2.so)"):
                    continue
                m = FRAME.match(row)
                if not m:
                    skip["unparsed"] += 1
                    continue
                off = int(m[3], 16)
                a = int(m[1], 16) - base - off
                if a not in sizes or off >= sizes[a] or m[2] not in aliases[a]:
                    skip["plt" if m[2].endswith("@plt") else "unmatched"] += 1
                    continue
                accepted[a] += 1
                path.append(hex(a))
                if a not in witnesses or (active and a not in covered):
                    witnesses[a] = (index, " ".join(path))
                if a in roots:
                    active = True
                if active:
                    covered.add(a)
        table("samples-" + profile, "rva sample_index xp2_path",
              ((hex(a), *witnesses[a]) for a in sorted(witnesses)))
        observed.append(accepted)
        anchored |= covered
        result[profile] = dict(sha256=expected, samples=len(stacks), load_base=hex(base),
                               accepted_frames=accepted.total(), rejected_frames=skip,
                               entries=len(accepted), below_boundary=len(covered))
    return observed, anchored, result


def traverse(roots, edges):
    paths = {a: (0, "", "") for a in roots}
    queue = deque(sorted(roots))
    while queue:
        src = queue.popleft()
        depth = paths[src][0] + 1
        for pc, kind, dest in edges.get(src, ()):
            if dest not in paths:
                paths[dest] = (depth, hex(src), hex(pc))
                queue.append(dest)
    return paths


# Promote specifically identified simulation callees only with a static witness.
MECHANICS = {
    "Utilities": "ComputeTurnsLeft ComputePercentComplete",
    "Rules::Economic::Instance": "GetGrowthThreshold AdjustForGameSpeed GetFoodConsumption GetHousingSurplusReduction GetAmenitiesNeeded GetHappinessFromSurplusAmenities GetHappinessGrowthModifier",
    "City::Growth": "AddGrowth GetOverallGrowthModifier GetHousingGrowthModifier GetHappinessGrowthModifier GetOtherGrowthModifier GetLoyaltyGrowthModifier",
    "City::Instance": "ChangePopulation",
    "Player::Processor": "DoTurnActivate DoTurn DoTurnDeactivate BeginTurn EndTurn BeginPhase EndPhase SetNeedsTurnActivate",
    "Game::Processor": "BeginPhase EndPhase",
    "Game::Calendar": "GetStartYear",
    "Game::Climate::Manager": "DoTurn",
    "Game::Religion": "DoTurn",
    "Game::RandomEvents": "DoTurn",
    "Quests::Manager": "DoTurn",
    "Formation::Movement": "PathValid PathNodeAdd PathInitialize PathAdd PathCost PathDest PathDestValid CalculateMovementPoints MovementCost TestMoveTo GeneratePath MoveTo",
    "Unit::Sight::Manager": "DoUpdateMap UpdateMap",
    "Unit::Placement": "Set",
    "Reporting::Notification::PlayerNotifications": "FindEndTurnBlocking GetEndTurnBlocking HasEndTurnBlocking",
    "Player::Techs": "ChangeResearchProgress SetResearchProgress SetResearchingTech ChangeCurrentResearchProgress",
    "Player::Culture": "CanFillAllPolicySlots ChangeCulturalProgress SetCulturalProgress SetProgressingCivic ChangeCurrentCulturalProgress",
    "Game::Techs": "GetTechCost",
    "Game::Culture": "GetCivicCost",
    "Barbarian::Instance": "OnTurnActivate CreateUnits",
    "FreeCities::Instance": "OnTurnActivate CreateUnits",
}
MECHANIC_NAMES = {"GameCore::" + group + "::" + method
                  for group, methods in MECHANICS.items() for method in methods.split()}


# Direct gameplay calls in scheduler, city activation, completion and population
# paths. Keep the virtual dispatch and callback evidence separate.
TURN_CALLEES = {
    0x2ba0b60: ("CalculateScore DoTurn DoCulture DoReligion DoTurnActivate "
                "ResetPlayerTurnResourceConsumption ExecuteImprovementCaptures "
                "GetTransferPlayer TransferCityByCulturalIdentity DoTurnResourceMaintenance "
                "SetProcessedTurn UpdateInfluenceMap"),
    0x2ba16f0: "RecordVisibilityLevels DoTurnDeactivate",
    0x2ba1770: "DoEndTurn",
    0x2ba17b0: "DoSetTurnComplete",
    0x28c8f50: ("DoTurnActivate DoBorderExpansion AssignCitizens Restore SetProjectProduction"),
    0x2858e80: "JustPopFront IsPillaged SetPillaged SetConstructionPlot SetEraCreatedToGameEra GetConstructionPlot PostCreateBuilding",
    0x2859570: ("AcquirePlots GetYieldPerWonderComplete GrantYield GetYieldPerBuildingComplete "
                "SetBuildingLocation SetEraCreatedToGameEra Update Restore GetBuildingLocation"),
    0x2894cf0: "ChangeNumCitizens DoPopulationChange",
}


SUBSYSTEMS = [
    ("victory", r"Game::Victory|Scoring::|::Victory|GameEffects::Requirements::(?:PlayerDefaultDefeat|Team\w*Victory|TeamHasHighestScore)"),
    ("effects and requirements", r"GameEffects::"),
    ("NPCs", r"Barbarian::|FreeCities::|AI::"),
    ("turns and decisions", r"::Processor::|::TurnManager::|Reporting::Notification::|Phase::"),
    ("commands", r"Messages::|::Operations::|::Commands::"),
    ("production", r"City::BuildQueue"),
    ("city growth and economy", r"City::Growth|City::Citizens|City::Buildings|City::Gold|City::Power|Rules::Economic"),
    ("treasury and trade", r"::Treasury::|::Trade::|Player::Resources::"),
    ("research and civics", r"::Techs::|::Culture::|Boost::|CivicNode::|TechNode::|Utilities::Compute"),
    ("religion", r"Religion::|::Pantheon"),
    ("diplomacy and congress", r"Diplomacy|Diplomatic|Congress::|Emergency::|Quests::|Player::Influence::"),
    ("combat", r"Combat|HealthModifiers"),
    ("movement and sight", r"Formation::|Pathfinder::|::Movement|::Sight::|::Visibility::"),
    ("units", r"Unit::|Player::Units::|ObjectPairing::"),
    ("cities and districts", r"City::|District::|Player::Cities::|Player::Districts::"),
    ("climate and events", r"Climate::|RandomEvents::|Fallout::"),
    ("map and geometry", r"Map::|Fractal::|PlotCoord::"),
    ("setup and randomness", r"Random::|Initializer::|Configuration::|RandomSeed|GetRandNum|SyncRandom"),
    ("players and governors", r"Player::|Governor::"),
]


def subsystem(name):
    head = name.partition("(")[0]
    return next((group for group, pattern in SUBSYSTEMS if re.search(pattern, head)), "world and rules")


DOMAIN = re.compile(
    r"GameCore::(?:City|Game|Unit|Player|Map|Trade|Diplomacy|Barbarian|FreeCities|Quests|"
    r"Emergency|Congress|Boost|Phase|District|Formation|Rules|Combat|Pathfinder|Governor|"
    r"Fractal|ObjectPairing|XP2|Reporting::Notification)::")
EFFECT_SYSTEM = re.compile(
    r"GameEffects::(?:ModifierSystem|RequirementSystem|Modifiers|RequirementSets|"
    r"GameEventHandler|PlotYields|ProposedCombat|CombatProposals|Objects|"
    r"Effects::(?:BaseEffect|DiplomacyBaseEffect|UnitEffect)|Collections::SimpleCollection|"
    r"Requirements::\w*Requirement|SimpleRequirementDefinition|SimpleModifierDefinition)::")


def category(name, root, handler, reachable, anchored, tags):
    if name.startswith("GameCore::ScopedRandom::"):
        return "unresolved", "no-scoped-draw-caller"
    if root == "snapshot":
        return "shared", "snapshot"
    if root and root not in ("script", "rules", "prior"):
        return "confirmed", "boundary-" + root
    for source in ("rng-owner", "unit-operation-legality", "unit-operation-aftermath", "lua-gameplay"):
        if source in tags:
            return "confirmed", source
    if "dirty-metadata" in tags:
        return "excluded", "archive-clear"
    head = name.partition("(")[0]
    method = head.rpartition("::")[2]
    if reachable and head in MECHANIC_NAMES and "$_" not in name:
        return "confirmed", "mechanic-callee"
    if name.startswith(("Localization::String::", "Localization::String& operator<<")) or re.fullmatch(
            r"Get\w*(?:Tooltip|HelpText|ConfirmationText|DetailText|ForUI|Icon|Sound|Animation)|"
            r"GetPhaseSound|ShowUI|InitializeVisualState|RestoreVisualState", method):
        return "presentation", "display"
    if re.search(r"(?:NotificationText|Description|VolcanoName|Logging|ResolutionTargetStrings|ChosenTargetNames)$", method):
        return "presentation", "display"
    if method in ("FromVariants", "ToVariants", "MakeLoggingDescription", "QueryInterface",
                  "GetResolutionTypeString", "GetTargetTypeString", "GetValueTypeNameID", "GetSubTypeNameID"):
        return "shared", "container-or-transport"
    if ("::Operations::" in head or "::Commands::" in head) and method in (
            "Create", "CreateHandler", "MakeRequest", "MakeRequests", "SetParameters", "GetType", "HoldCycling"):
        return "shared", "command-construction"
    if "inactive-operation" in tags and "active-operation" not in tags:
        return "excluded", "inactive-implementation"
    if "active-operation" in tags and "ExecuteScript::" not in head:
        return "confirmed", "active-handler"
    if handler:
        if re.search(r"::(?:Jump|Upgrade|DistrictProduction|CondemnHeretic|HarvestWonder|SpreadDissent|Build|Economic)::", head):
            return "candidate", "conditional-handler"
        if re.search(r"::(Hero\w+|\w*Clan|StartObserverMode|GamePaused|PlayerConnectionChange|"
                     r"PlayerSnapshotStatus|PlayerSwap|NameCity|NameUnit|PetTheDog|SpyZombify|"
                     r"ExecuteScript|XP3|BaseHandler)::", head):
            return "unresolved", "conditional-or-shared-handler"
        return "confirmed", "registered-dispatch"
    if "rng-caller" in tags and name.startswith("void GameCore::Utilities::ShuffleArray<"):
        return "candidate", "rng-shuffle"
    if name.startswith(("FixedPointT<8u>::", "std::", "eastl::", "Types::", "Serialization::", "fastdelegate::",
                        "Platform::", "String::", "Data::", "Lua::", "GameCore::Utilities::",
                        "GameCore::Types::", "GameCore::Context::Globals::", "GameCore::Lua::",
                        "GameCore::Message::", "GameCore::Definition::", "GameCore::Definitions::",
                        "GameCore::Stopwatch::", "GameCore::HashID::", "GameCore::ParentPtr<",
                        "GameCore::Optional<", "GameCore::IndexList<", "GameEffects::Logging::",
                        "GameEffects::Memory::", "GameEffects::Factories::", "GameEffects::AutoRegister",
                        "FAuto", "RecycledIDContainer<", "TrackedValue::")):
        return "shared", "infrastructure-or-rule-access"
    if re.search(r"\b(?:std::__1|eastl|Types)::\w+(?:<|::)", head) or method in (
            "Write", "Read", "Log", "DebugPrint", "DebugPrintBody", "toString", "IsKindOf",
            "IsFinalKindOf", "GetTypeInfo", "GetTypeName", "GetMetaDataValue", "GetEffectNameTextKey",
            "PushTextArguments", "Register", "RegisterComponent", "CreateComponent", "GetInstanceName",
            "Get", "Edit", "GetInstance", "Uninitialize", "InitializePostLoad", "MakeParameters",
            "GetParameters", "EditParameters", "GetHash", "GetTypeHash", "GetOperationHash",
            "GetCommandHash", "GetHandlerFromHash", "GetHandlerIDFromHash", "GetOperationType",
            "GetCommandType", "GetOperationName", "GetCommandName", "ReadParameters", "WriteParameters", "GetHandlerName", "GetName", "GetDescription",
            "GetClassName", "RegisterEvents", "GetSignals", "GetParent", "GetComponentID", "GetID"):
        return "shared", "container-or-transport"
    if method.startswith(("Log", "Debug", "Serialize", "Deserialize", "GetDebug", "GetLog", "GetDisplay")):
        return "shared", "diagnostics"
    if method.startswith(("~", "operator")) or method == head.rpartition("::")[0].rpartition("::")[2]:
        return "shared", "object-lifetime"
    if re.search(r"::(?:HeroesManager|Heroes?|Hero\w+|\w*Clan|ClansManager|SecretSociety\w*|"
                 r"XP3|SpyZombify|Autoplay|WorldBuilder|UnitTest|Advisor|PetTheDog|StartObserverMode)::", head):
        return "excluded", "other-mode-or-tools"
    if "::$_" in name and "::operator()(" not in name:
        return "shared", "closure-lifetime"
    if "active-rule" in tags:
        return "candidate", "stock-rule"
    if name.startswith("GameCore::AI::"):
        # The earlier major NPC activation and Free Cities notes identify side
        # effects around policy callbacks. Keep these wrappers, omit scoring.
        if "::BehaviorTree::Barbarian" in head or ("npc" in tags and method in (
                "DoTurnActivate", "DoTurn", "DoTurnDeactivate", "DoOffTurn", "UpdateState", "Execute")):
            return "candidate", "npc-support"
        return "unresolved", "policy-or-shared-ai"
    if reachable and "turn-callee" in tags:
        return "confirmed", "turn-callee"
    if name.startswith("GameCore::Context::Achievements::"):
        return "excluded", "achievements"
    if "::ExecuteScript::" in head:
        return "unresolved", "script-handler"
    if name.startswith(("GameCore::Exports::", "GameCore::GameSummary::", "GameCore::Messages::")):
        return "excluded", "transport-or-facade"
    if re.search(r"::(?:GlobalParameters|Component|Reflection|ClassParameters)::", head):
        return "shared", "parameter-access"
    if re.search(r"::(?:Gossip|History|NameManager|LocalOptions|Cache|Analysis)::", head):
        return "unresolved", "mixed-output"
    if re.search(r"(?:SecretSociet|Clans?|Heroes|Hero(?!ic)|Zomb|Monopol|Industry|Corporation|Observer|"
                 r"Visualiz|PreviewText|ActionNameText|ActionEffectText|AutoPlay|ToString)", head):
        return "unresolved", "mixed-mode-or-display"
    if method.startswith(("GetLocal", "SetLocal", "GetUI", "GetObserver", "GetAi", "GetAI",
                          "GetActiveAI", "GetAutoPlay", "GetPlayerColor", "GetSound",
                          "Show", "GetMessage", "GetText", "GetToolTip", "GetIcon")):
        return "unresolved", "mixed-output"
    if name.startswith("GameCore::Reporting::Notification::") and not re.search(
            r"Expired|Blocking|CanActivate|AutoActivate|Dismiss|Decision", method):
        return "unresolved", "mixed-notification"
    if not (DOMAIN.match(head) or EFFECT_SYSTEM.match(head)):
        return "unresolved", "review"
    if method.startswith(("Edit", "Register", "Read", "Write", "SendNotification", "SubscribeTo")) or method.endswith(("AI", "Ai")):
        return "shared", "access-or-plumbing"
    if not re.match(r"[A-Z]\w*$", method):
        return "unresolved", "review"
    if anchored:
        return "candidate", "profile"
    if tags & {"annotated", "referenced", "audited"}:
        return "candidate", "prior-mechanics"
    if "rng-caller" in tags:
        return "candidate", "rng-caller"
    if reachable:
        return "candidate", "static-path"
    if "virtual-method" in tags:
        return "candidate", "virtual-method"
    return "unresolved", "review"


def main():
    import prior_re
    require(digest(IMAGE) == MODULE, "incorrect Linux XP2 image")
    OUT.mkdir(parents=True, exist_ok=True)
    aliases, sizes, vtables = symbols()
    names = {a: entries[0] for a, entries in aliases.items()}
    prior = prior_re.collect(OUT, IMAGE, sizes)
    rules, missing = prior_re.effects(IMAGE, names)
    roots = select_roots(names, ROOTS)
    reviewed = select_roots(names, REVIEWED)
    reviewed.update({0x293e7f0: "movement", 0x293e8d0: "movement", 0x293eb30: "movement",
                     0x2b8dc20: "research", 0x2a34420: "victory", 0x2a34540: "victory",
                     0x2a34650: "victory"})
    # Only reviewed XP2 mechanic notes contribute scope. Some notification
    # overrides and growth getters occur inside compact ranges of entries.
    for topic in ("blocking", "civics", "combat", "growth", "skip_turn", "victory",
                  "geometry", "movement", "production", "fortify", "policies",
                  "stockpile", "luxury", "influence"):
        doc = (ROOT / "docs" / (topic + ".md")).read_text()
        entries = {int(text, 16) for text in re.findall(r"0x[0-9a-f]{7}\b", doc)}
        if topic in ("blocking", "growth"):
            for start, end in re.findall(r"(0x[0-9a-f]{7})[–-](0x[0-9a-f]{7})", doc):
                lo, hi = int(start, 16), int(end, 16)
                require(lo in names and hi in names and 0 < hi - lo < 4096, "unexpected entry range")
                entries.update(range(lo, hi))
        for a in entries:
            name = names.get(a, "")
            if not (DOMAIN.match(name) or name.startswith(("GameEffects::Requirements::", "GameEffects::RequirementSets::"))):
                continue
            if not any(t in name for t in ("::GetOperationHash(", "::GetHash(", "::operator==(")):
                reviewed.setdefault(a, topic)

    # Implementation links are a cross-check against the native symbol table.
    # They neither seed reachability nor establish a function's gameplay role.
    indexed = set()
    for path in sorted((ROOT / "docs/functions").glob("*.tsv")):
        with path.open(newline="") as f:
            for row in csv.DictReader(f, delimiter="\t"):
                a = int(row["rva"], 16)
                require(a in names, f"{path.name}: {a:#x} is not an XP2 entry")
                indexed.add(a)
    edges, pointers, relocs, indirect, unresolved = references(sizes)
    require((0x2a0c76c, "call", 0x2b5aa00) in edges[0x2a0c750], "PLT check failed")
    tags = prior_re.findings(OUT, IMAGE, MODULE, names, sizes, edges)
    for a, evidence in prior.items():
        tags[a].update(evidence)
    for caller, selectors in TURN_CALLEES.items():
        todo = set(selectors.split())
        for _, kind, target in edges[caller]:
            method = names[target].partition("(")[0].rpartition("::")[2]
            if kind in ("call", "jmp") and method in selectors.split() and names[target].startswith("GameCore::"):
                tags[target].add("turn-callee")
                todo.discard(method)
        require(not todo, f"missing gameplay callees at {caller:x}: {todo}")
    active = prior_re.registry(MODULE, names, vtables, relocs, edges)
    handlers, families = dispatch(names, edges, pointers, vtables, relocs, indirect, active, tags)
    callbacks(names, edges, pointers)
    bindings, lua = scripts(names, pointers)
    observed, anchored, profiles_info = profiles(aliases, sizes, roots)
    roots.update({a: "script" for a in bindings})
    rule_ids = {}
    for a, name in names.items():
        owner = name.partition("(")[0].rpartition("::")[0]
        if owner in rules and ("$_" not in name or "::operator()(" in name):
            tags[a].add("active-rule")
            rule_ids[a] = rules[owner]
        if name.startswith("GameCore::AI::BehaviorTree::Barbarian"):
            tags[a].add("npc")
    initial = traverse(roots, edges)
    for a in sorted((reviewed.keys() | tags.keys()) - initial.keys()):
        if a in reviewed:
            roots[a] = "review"
        elif tags[a] & {"lua-gameplay", "rng-owner", "unit-operation-legality", "unit-operation-aftermath"}:
            roots[a] = "prior"
        elif a in rule_ids and "$_" not in names[a] and category(names[a], None, False, False, False, tags[a])[0] == "candidate":
            roots[a] = "rules"
    paths = traverse(roots, edges)
    # Check virtual overrides on concrete gameplay classes seen on a static
    # path. No call edge is implied by membership in the table alone.
    owners = {names[a].partition("(")[0].rpartition("::")[0] for a in paths}
    for owner in sorted(owners & vtables.keys()):
        if not DOMAIN.match(owner) or re.search(r"::(?:Operations|Commands|Reporting)::", owner):
            continue
        base, length = vtables[owner]
        for slot in range(base + 16, base + length, 8):
            target = relocs.get(slot)
            if target in names and names[target].startswith(owner + "::"):
                tags[target].add("virtual-method")
    sampled = set().union(*observed)
    addresses = sorted(paths.keys() | sampled | tags.keys() | indexed)
    counts, reasons, cross = Counter(), Counter(), Counter()
    by_tag, systems = defaultdict(Counter), defaultdict(Counter)
    rows, work = [], []
    for a in addresses:
        if a in reviewed:
            label, reason = "confirmed", "reviewed-" + reviewed[a]
        else:
            label, reason = category(names[a], roots.get(a), a in handlers, a in paths, a in anchored, tags[a])
        if a in indexed:
            tags[a].add("implementation-index")
        counts[label] += 1
        reasons[reason] += 1
        for tag in tags[a]:
            by_tag[tag][label] += 1
        if a in sampled:
            cross[label] += 1
        depth, parent, site = paths.get(a, ("", "", ""))
        family = subsystem(names[a])
        rows.append((hex(a), label, reason, roots.get(a, ""), depth, parent, site,
                     *(profile[a] for profile in observed), int(a in anchored),
                     len(aliases[a]), family, ",".join(sorted(tags[a])), rule_ids.get(a, ""), names[a]))
        if label in ("confirmed", "candidate"):
            systems[family][label] += 1
            work.append(rows[-1])
    columns = "rva class reason root depth parent site frames100 frames95 anchored aliases subsystem evidence rule symbol"
    table("functions", columns, rows)
    table("worklist", columns, sorted(work, key=lambda r: (r[11], r[1] != "confirmed", int(r[0], 16))))
    links = [(hex(a), hex(pc), kind, hex(dst)) for a in sorted(paths)
             for pc, kind, dst in sorted(edges.get(a, ()))]
    table("edges", "source site kind target", links)
    assigned = {pc for a in paths for pc, kind, _ in edges.get(a, ()) if kind == "virtual"}
    gaps = [(hex(a), hex(pc), kind, operand) for a in sorted(paths)
            for pc, kind, operand in unresolved.get(a, ()) if pc not in assigned]
    table("unresolved", "source site kind operand", gaps)
    require(set(handlers) <= paths.keys(), "unreachable dispatch target")
    baseline = {"0x288a900", "0x2be3380", "0x2d57990", "0x2d57aa0", "0x2946a80", "0x2da4380"}
    require(baseline <= {row[0] for row in rows if row[1] == "confirmed"}, "mechanics missing")
    result = dict(module=IMAGE.name, sha256=MODULE, symbol_entries=len(names),
                  symbol_rows=sum(map(len, aliases.values())), roots=Counter(roots.values()),
                  static=len(paths), entries=len(addresses), classes=counts, reasons=reasons,
                  worklist=len(work), subsystems=systems, prior=len(prior), by_tag=by_tag,
                  prior_selected=sum(int(r[0], 16) in prior for r in work),
                  active_rules=len(rules), unmapped_rules=missing, active_operations=len(active),
                  sampled=len(sampled), sampled_only=len(sampled - paths.keys()), anchored=len(anchored),
                  sampled_only_anchored=len(anchored - paths.keys()), static_only=len(paths.keys() - sampled),
                  both_profiles=len(set(observed[0]) & set(observed[1])),
                  sampled_classes=cross, profiles=profiles_info,
                  edges=Counter(row[2] for row in links), unresolved_sites=Counter(row[2] for row in gaps),
                  virtual_sites=len(assigned), virtual_targets=len(handlers), slots=families, scripts=lua)
    summary = json.dumps(result, indent=2, sort_keys=True)
    (OUT / "summary.json").write_text(summary + "\n")
    print(summary)


if __name__ == "__main__":
    main()
