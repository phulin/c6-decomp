from pathlib import Path
import unittest
from unittest.mock import patch
from tempfile import TemporaryDirectory

from effect_coverage import xml_rules
from runtime_worklist import (accessor_evidence, external_accessors, DEAL_LABELS, OWNER_LABELS,
                              VISIBILITY_REPORTS, visibility_reports,
                              behavior, cache_constructors, enclosing, exclusion, expand, homes,
                              resolution_strings, RESOLUTION_CALLERS, RESOLUTION_SLOTS, RESOLUTION_TARGETS,
                              split_method, tier, TIERS)


class RuntimeWorklist(unittest.TestCase):
    def test_behavior_filter(self):
        owner = "GameEffects::Requirements::PlotWonderEra"
        for method in ("PlotRequirement_OnInitialize", "OnBuildingPillageChanged", "TestPlot"):
            self.assertEqual(behavior(f"{owner}::{method}()"), (owner, method))
        for method in ("PlotWonderEra", "~PlotWonderEra", "GetEffectNameTextKey", "GetTypeName",
                       "OnInitialize()::$_4::operator"):
            self.assertIsNone(behavior(f"{owner}::{method}()"))
        self.assertIsNone(behavior("GameEffects::Effects::DiplomacyAgendaHorseLord::Apply()"))

    def test_xml_evidence(self):
        with TemporaryDirectory() as d:
            path = Path(d) / "DLC/p/data"
            path.mkdir(parents=True)
            (path / "test.xml").write_text("""<GameInfo>
                <Requirements><Row RequirementId="R" RequirementType="CHECK"/></Requirements>
                <RequirementArguments><Row RequirementId="R" Name="CollectionType" Value="PLAYERS"/>
                    <Row RequirementId="R" Name="Other" Value="SKIP"/></RequirementArguments>
                <DynamicModifiers><Row ModifierType="T"><EffectType>GRANT</EffectType></Row>
                    <Row ModifierType="unused" EffectType="SKIP"/></DynamicModifiers>
                <Modifiers><Row ModifierId="M" ModifierType="T"/></Modifiers>
            </GameInfo>""")
            with patch("effect_coverage.IMAGE", Path(d) / "test.so"):
                self.assertEqual({r[:3] for r in xml_rules()},
                                 {("CHECK", "R", ""), ("PLAYERS", "R", ""), ("GRANT", "M", "T")})

    def test_dlc_uses_base_modifier(self):
        with TemporaryDirectory() as d:
            base = Path(d) / "Base/assets/gameplay/data"
            dlc = Path(d) / "DLC/test/data"
            base.mkdir(parents=True)
            dlc.mkdir(parents=True)
            (base / "modifiers.xml").write_text("""<GameInfo>
                <DynamicModifiers><Row ModifierType="T" EffectType="E"/></DynamicModifiers>
                <Modifiers><Row ModifierId="base" ModifierType="T"/></Modifiers></GameInfo>""")
            (dlc / "use.xml").write_text("""<GameInfo><Modifiers>
                <Row ModifierID="dlc" ModifierType="T"/></Modifiers></GameInfo>""")
            with patch("effect_coverage.IMAGE", Path(d) / "test.so"):
                self.assertEqual(list(xml_rules()),
                                 [("E", "dlc", "T", "test/data/use.xml", "Base/assets/gameplay/data/modifiers.xml")])

    def test_enclosing_requires_unique_overload(self):
        scope = {"a": {"symbol": "C::f(int) const::$_0::operator()()"},
                 "b": {"symbol": "C::f(float)::{lambda(int)#1}::operator()(int)"},
                 "c": {"symbol": "C::g()::Local::Local()"}}
        symbols = [{"symbol": "C::f(int) const", "rva": "x"},
                   {"symbol": "C::f(float)", "rva": "y"}, {"symbol": "C::f(float)", "rva": "z"},
                   {"symbol": "C::g()", "rva": "p"}]
        self.assertEqual(enclosing(scope, set(scope), [], symbols), {"a": "x", "c": "p"})

    def test_distinct_paths_and_folded_evidence(self):
        scope = {"a": {"symbol": "AI::Tree::Update()"},
                 "b": {"symbol": "AI::Tree::Update()::$_0::operator()()"},
                 "c": {"symbol": "C::g()"}, "d": {"symbol": "C::f()"},
                 "e": {"symbol": "C::h()"}, "f": {"symbol": "C::k()"}}
        def edge(a, scenario, tier):
            return dict(rva=a, scenario=scenario, tier=tier, screened="1", role="other-body",
                        root="r", path="r " + a, depth="1")
        inputs = {
            "symbols": [dict(rva="a", **scope["a"])],
            "npc_policy": [edge("a", "combined", "stack"), edge("a", "city-state", "stack"),
                           edge("b", "combined", "direct"), edge("b", "barbarian", "direct"),
                           edge("c", "listeners", "virtual"), edge("e", "listeners", "direct")],
            "npc_roots": [dict(rva="r", scenario=k, evidence="root") for k in ("combined", "listeners")],
            "lua_review": [dict(rva="a", mode="all", role="other-body", path="r a", depth="1")],
            "sampling": [dict(rva="d", candidate="1", finding="check"),
                         dict(rva="f", candidate="0", skip="1")],
            "unvisited": [dict(rva="f", role="other-body", category="behavior-review")],
        }
        work = {}
        with patch("runtime_worklist.read", lambda name, *args: inputs.get(name, [])), \
             patch("runtime_worklist.table") as audit:
            details = expand(work, scope, {"e"})
        self.assertEqual({a: row[0] for a, row in work.items()},
                         {"a": "npc-direct", "c": "listeners", "d": "sample"})
        self.assertEqual(details["a"][:4], ("direct", "stack", "", "all"))
        self.assertEqual(details["a"][6], "b")
        self.assertEqual(len(audit.call_args.args[-1]), 6)

    def test_npc_logging_can_mutate_state(self):
        scope = {"0x20f5870": {"symbol": "GameCore::AI::MayhemTracker::LogCapture()"},
                 "0x20601d0": {"symbol": "GameCore::AI::LogIt()"}}
        inputs = {
            "npc_policy": [dict(rva=a, scenario="listeners", tier="virtual", screened="1",
                                role="other-body", root="r", path="r " + a, depth="1") for a in scope],
            "npc_roots": [dict(rva="r", scenario="listeners", evidence="root")],
        }
        work = {}
        with patch("runtime_worklist.read", lambda name, *args: inputs.get(name, [])), \
             patch("runtime_worklist.table") as audit:
            expand(work, scope, set())
        self.assertEqual(set(work), {"0x20f5870"})
        self.assertEqual(audit.call_args.args[-1][0][2], "npc-diagnostic")

    def test_move_dispatch_scope(self):
        def check(a, path, *others):
            return exclusion(a, [dict(path=p) for p in (path, *others)], [], None, [], [])

        hut = "0x2195f60 0x2196510 0x21977f0"
        self.assertEqual(check("0x21977f0", hut), "unconfigured-npc-move")
        self.assertEqual(check("0x219c9d0", hut + " 0x219c9d0"), "unconfigured-npc-move")
        self.assertIsNone(check("0x21977f0", hut, "other 0x21977f0"))
        self.assertIsNone(check("0x21977f0", hut + "0 0x21977f0"))
        self.assertIsNone(check("0x219fa50", "0x2196510 0x219aba0 0x219fa50"))
        self.assertIsNone(check("0x219bdc0", "0x2196510 0x219bdc0"))
        self.assertIsNone(check("0x2139dd0", "0x2135640 0x2139dd0"))
        agenda = "0x29f7180 0x2b318a0 0x2b30de0 0x2135460"
        self.assertEqual(check("0x215a6f0", agenda + " 0x215a6f0"), "major-agenda")
        self.assertIsNone(check("0x2135460", agenda, "0x2b30de0 0x2135460"))

    def test_garrison_requires_only_the_reviewed_major_path(self):
        target = "0x1fe0830"
        path = "0x21991a0 " + target
        policy = [dict(path=path)]
        self.assertEqual(exclusion(target, policy, [], None, [], []), "major-garrison")
        self.assertIsNone(exclusion(target, policy + [dict(path="other " + target)], [], None, [], []))
        self.assertIsNone(exclusion(target, policy, [dict(path=path, confidence="stock-path")], None, [], []))

    def test_military_explorers_require_only_the_reviewed_major_path(self):
        target = "0x214bcd0"
        path = "0x214a100 0x214a360 " + target
        policy = [dict(path=path), dict(path=path + " 0x214d410")]
        self.assertEqual(exclusion(target, policy, [], None, [], []), "major-explorers")
        self.assertIsNone(exclusion(target, policy + [dict(path="other " + target)], [], None, [], []))
        self.assertIsNone(exclusion(target, policy, [dict(path=path, confidence="stock-path")], None, [], []))
        self.assertIsNone(exclusion(target, policy, [], dict(mode="all"), [], []))
        self.assertIsNone(exclusion(target, policy, [], None, [dict(candidate="1")], []))
        self.assertIsNone(exclusion(target, policy, [], None, [], [dict(category="behavior-review")]))
        self.assertIsNone(exclusion("0x214a360", policy, [], None, [], []))

    def test_emergency_operation_requires_only_reviewed_member_paths(self):
        for tail in ("0x2147e70", "0x2147e70 0x214ee60"):
            target = tail.split()[-1]
            policy = [dict(path=caller + " " + tail) for caller in ("0x2149d00", "0x2062670")]
            self.assertEqual(exclusion(target, policy, [], None, [], []), "major-emergency")
            self.assertIsNone(exclusion(target, policy + [dict(path="other " + tail)], [], None, [], []))
            self.assertIsNone(exclusion(target, policy, [dict(path=tail, confidence="conditional")], None, [], []))
            self.assertIsNone(exclusion(target, policy, [dict(**policy[0], confidence="stock-path")], None, [], []))
            self.assertIsNone(exclusion(target, policy, [], dict(mode="all"), [], []))
            self.assertIsNone(exclusion(target, policy, [], None, [dict(candidate="1")], []))
            self.assertIsNone(exclusion(target, policy, [], None, [], [dict(category="behavior-review")]))
        self.assertIsNone(exclusion("0x214ee60", [dict(path="0x2149d00 0x214ee60")], [], None, [], []))
        self.assertIsNone(exclusion("0x2149d00", policy, [], None, [], []))

    def test_move_filter_retains_audit_and_stronger_witnesses(self):
        a, b = "0x2138010", "0x213c570"
        name = "GameCore::AI::Homeland::PlotReligiousCombatMoves()"
        scope = {a: dict(symbol=name), b: dict(symbol=name + "::$_3::operator()()")}
        def edge(x, path):
            return dict(rva=x, scenario="combined", tier="direct", screened="1",
                        role="other-body", root="0x2135640", path=path, depth="1")
        path = "0x2135640 " + a
        inputs = {
            "symbols": [dict(rva=a, symbol=name)],
            "npc_roots": [dict(rva="0x2135640", scenario="combined", evidence="root")],
            "npc_policy": [edge(a, path), edge(b, path + " " + b)],
            "sampling_expansion": [dict(rva=a, root="0x2135640", depth="1", path=path,
                                        role="other-body", family="npc", confidence="conditional")],
        }
        work = {}
        with patch("runtime_worklist.read", lambda name, *args: inputs.get(name, [])), \
             patch("runtime_worklist.table") as audit:
            expand(work, scope, set())
            self.assertFalse(work)
            self.assertEqual([r[:3] for r in audit.call_args.args[-1]],
                             [(a, a, "unconfigured-npc-move"), (b, a, "unconfigured-npc-move")])
            inputs["sampling_expansion"][0]["confidence"] = "stock-path"
            expand(work, scope, set())
            self.assertEqual(work[a][0], "npc-direct")

    def test_visibility_reports(self):
        scope = {a: dict(symbol=f"GameCore::{owner}::RestoreVisibility()", reach="outside")
                 for a, (owner, _) in VISIBILITY_REPORTS.items()}
        callers = {a: parents.copy() for a, (_, parents) in VISIBILITY_REPORTS.items()}
        inputs = {"unvisited": [dict(rva=a, role="other-body", category="behavior-review", callers="")
                                for a in scope]}
        with patch("runtime_worklist.read", lambda name, *args: inputs.get(name, [])), \
             patch("runtime_worklist.table") as audit:
            reports = visibility_reports(scope, callers)
            self.assertEqual(reports, set(scope))
            work = {}
            expand(work, scope, set(), reports=reports)
            self.assertFalse(work)
            self.assertEqual({r[2] for r in audit.call_args.args[-1]}, {"visibility-output"})
            a = "0x2a07040"
            inputs["sampling"] = [dict(rva=a, candidate="1", finding="live sample")]
            expand(work, scope, set(), reports=reports)
            self.assertEqual(work[a][0], "sample")
            self.assertFalse(visibility_reports(scope, callers, {a}))
            inputs["callbacks"] = [dict(target=a)]
            self.assertFalse(visibility_reports(scope, callers))
            del inputs["callbacks"]
            callers[a].add("other")
            self.assertFalse(visibility_reports(scope, callers))

    def test_lua_visual_review(self):
        def check(a, mode="registered", policy=None):
            return exclusion(a, policy or [], [], dict(mode=mode), [], [])
        self.assertEqual(check("0x2d312b0"), "lua-presentation")
        self.assertEqual(check("0x2cd0490"), "lua-presentation")
        self.assertIsNone(check("0x2d2f690"))  # Manager can auto-activate notifications.
        self.assertIsNone(check("0x2cd0490", "non-ui"))
        self.assertIsNone(check("0x2cd0490", policy=[dict(path="r 0x2cd0490")]))

    def test_cache_constructors_require_exclusive_consumers(self):
        ctor, helper, consumer = "0x2758650", "0x2758280", "0x2757be0"
        scope = {
            ctor: dict(symbol="GameCore::GameGreatPeople::Reflection::TimelineEntry1::TimelineEntry1(X const&)",
                       reach="outside"),
            helper: dict(symbol="eastl::vector<X>::push_back(X const&)", reach="outside"),
            consumer: dict(symbol="GameCore::Cache::Game::GreatPeople::Fill()", group="excluded",
                           reason="output", reach="outside"),
        }
        callers = {ctor: {helper}, helper: {consumer}}
        inputs = {}
        with patch("runtime_worklist.read", lambda name: inputs.get(name, [])):
            self.assertEqual(cache_constructors(scope, callers), {ctor})
            for parents in (set(), {consumer, "gameplay"}, {consumer, ctor}):
                self.assertFalse(cache_constructors(scope, {ctor: {helper}, helper: parents}))
            for table in ("references", "pointers", "callbacks", "members", "slots", "virtual"):
                for target in scope:
                    inputs[table] = [dict(target=target)]
                    self.assertFalse(cache_constructors(scope, callers))
                inputs.clear()
            self.assertFalse(cache_constructors(scope, callers, {helper}))
            scope[helper]["symbol"] = "Registry::Register(eastl::vector<X> const&)"
            self.assertFalse(cache_constructors(scope, callers))
            scope[helper]["symbol"] = "eastl::vector<X>::push_back(X const&)"
            scope[helper]["reach"] = "stock"
            self.assertFalse(cache_constructors(scope, callers))

    def test_cache_filter_retains_accounting_and_stronger_evidence(self):
        a, b = "0x272f070", "other"
        name = "GameCore::Emergency::Reflection::DynamicData1::DynamicData1()"
        scope = {a: dict(symbol=name), b: dict(symbol=name)}
        inputs = {"unvisited": [dict(rva=x, role="constructor", category="lifecycle-service", callers="")
                                for x in scope]}
        with patch("runtime_worklist.read", lambda name, *args: inputs.get(name, [])), \
             patch("runtime_worklist.table") as audit:
            work = {}
            expand(work, scope, set(), {a})
            self.assertEqual(set(work), {b})
            self.assertEqual(audit.call_args.args[-1][0][:3], (a, a, "cache-reflection"))
            inputs["sampling"] = [dict(rva=a, candidate="1", finding="observed")]
            expand(work, scope, set(), {a})
            self.assertEqual(work[a][0], "sample")

    def test_resolution_strings_require_exclusive_cache_paths_and_slots(self):
        base = "GameCore::Congress::Resolution"
        callers = {a: parents.copy() for a, parents in RESOLUTION_CALLERS.items()}
        outputs = callers.keys() | set().union(*callers.values())
        scope = {a: dict(reach="outside", group="excluded", reason="output", symbol="GameCore::Cache::X()")
                 for a in outputs}
        inputs = dict(slots=[], bases=[], pointers=[], indirect=[
            dict(source=a, displacement=slot) for slot, (a, _) in RESOLUTION_SLOTS.items()])
        for i, (kind, group) in enumerate(RESOLUTION_TARGETS.items()):
            owner = base + kind + "Target"
            inputs["bases"].append(dict(derived=owner, base=base + "Target"))
            for slot, a in zip(RESOLUTION_SLOTS, group, strict=True):
                callers[a] = set()
                scope[a] = dict(reach="outside", symbol=owner + "::" + RESOLUTION_SLOTS[slot][1] + "() const")
                inputs["slots"].append(dict(target=a, owner=owner, slot=slot, address_point=hex(i * 512)))
                inputs["pointers"].append(dict(target=a, storage=hex(i * 512 + int(slot, 16))))
        with patch("runtime_worklist.read", lambda name: inputs.get(name, [])):
            leads = resolution_strings(scope, callers)
            self.assertEqual(len(leads), 67)
            self.assertEqual(leads - (callers.keys() - outputs), {"0x280cdc0", "0x2c58440", "0x2c58460"})
            for a in ("0x2c58620", "0x2c58420", "0x280ba50", "0x2c58460"):
                self.assertFalse(resolution_strings(scope, {**callers, a: callers[a] | {"other"}}))
                self.assertFalse(resolution_strings(scope, callers, {a}))
            for name in ("slots", "pointers", "indirect", "bases"):
                with patch.dict(inputs, {name: inputs[name][1:]}):
                    self.assertFalse(resolution_strings(scope, callers))
            for name in ("callbacks", "members", "references", "virtual", "pointers"):
                row = dict(target="0x2c5a170", storage="0x123")
                with patch.dict(inputs, {name: inputs.get(name, []) + [row]}):
                    self.assertFalse(resolution_strings(scope, callers))
            with patch.dict(inputs, lua_mentions=[dict(method="GetResolutions")]):
                self.assertFalse(resolution_strings(scope, callers))
            scope["0x2c58910"]["symbol"] = base + "PlayerTarget::GetChosenTargetIndices() const"
            self.assertFalse(resolution_strings(scope, callers))

    def test_resolution_filter_preserves_evidence_and_accounting(self):
        a, b = "0x2c58910", "0x2c58a00"
        scope = {a: dict(symbol="C::GetChosenTargetNames()"), b: dict(symbol="C::GetChosenTargetIndices()")}
        inputs = {"unvisited": [dict(rva=x, role="game-access", category="access-adapter", callers="")
                                for x in scope]}
        with patch("runtime_worklist.read", lambda name, *args: inputs.get(name, [])), \
             patch("runtime_worklist.table") as audit:
            work = {}
            expand(work, scope, set(), resolution_only={a})
            self.assertEqual(set(work), {b})
            self.assertEqual(audit.call_args.args[-1][0][:3], (a, a, "resolution-output"))
            inputs["lua_review"] = [dict(rva=a, mode="current", role="game-access", binding="C", path=a, depth="0")]
            expand(work, scope, set(), resolution_only={a})
            self.assertEqual(work[a][0], "lua")

    def test_interface_guid_requires_export_lookup(self):
        a, query = "0x2c7b570", "0x2c7b2a0"
        owner = "GameCore::Exports::CityCommands"
        scope = {
            a: dict(reach="outside", symbol="GameCore::Interfaces::ICityCommands1::GetInterfaceId()", bytes="21"),
            query: dict(reach="outside", group="excluded", reason="output",
                        symbol=owner + "::QueryInterface(Types::guid_t)"),
        }
        inputs = dict(slots=[dict(target=query, owner=owner, slot="0x0", address_point="0x100")],
                      pointers=[dict(target=query, storage="0x100")])
        callers = {a: {query}, query: set()}
        with patch("runtime_worklist.read", lambda name: inputs.get(name, [])):
            self.assertEqual(external_accessors(scope, callers, {}), {a: "interface-guid"})
            for name in ("slots", "pointers"):
                with patch.dict(inputs, {name: []}):
                    self.assertFalse(external_accessors(scope, callers, {}))
            for target in scope:
                for name in ("members", "virtual", "callbacks"):
                    with patch.dict(inputs, {name: [dict(target=target)]}):
                        self.assertFalse(external_accessors(scope, callers, {}))
                self.assertFalse(external_accessors(scope, callers, {}, {target}))
                self.assertFalse(external_accessors(scope, {**callers, target: {"other"}}, {}))
            self.assertFalse(external_accessors(scope, callers, {a: [("call", "other")]}))
            scope[query]["symbol"] = owner + "::Execute()"
            self.assertFalse(external_accessors(scope, callers, {}))

    def test_engine_interface_requires_setup_dispatch(self):
        a, setup = "0x290bbc0", "0x290ba80"
        scope = {a: dict(reach="outside", bytes="21", symbol="GameCore::Interfaces::IEngineUtility1::GetInterfaceId()"),
                 setup: dict(reach="outside", symbol="GameCore::Context::Globals::SetEngineUtility("
                                                     "GameCore::Interfaces::IEngineUtility1*)")}
        callers = {a: {setup}, setup: {"0x290c460", "0x2c7c9f0"}}
        inputs = dict(indirect=[dict(source=setup, site=site, operand=operand) for site, operand in
                                [("0x290bab2", "*%r15"), ("0x290bac3", "*0x10(%rcx)"), ("0x290badb", "*0x18(%rax)")]])
        with patch("runtime_worklist.read", lambda name: inputs.get(name, [])):
            self.assertEqual(external_accessors(scope, callers, {}), {a: "interface-guid"})
            inputs["indirect"].pop()
            self.assertFalse(external_accessors(scope, callers, {}))

    def test_label_paths_require_reviewed_bindings_and_slots(self):
        signatures, callers, slots, bindings = accessor_evidence()
        scope = {a: dict(symbol=name, reach="outside") for a, name in signatures.items()}
        callers = {a: callers.get(a, set()) for a in scope}
        outgoing = {a: [("jmp", "0x2b31a90" if "GetOwnerName" in name else "0x2b31ad0")]
                    for a, name in OWNER_LABELS.items()}
        inputs = dict(lua_entries=[], pointers=[], references=[], slots=[], bases=[], indirect=[])
        for a, (owner, method, registration, source, address) in bindings.items():
            inputs["lua_entries"].append(dict(rva=a, owner=owner, method=method, registration=registration,
                                              stock_script="0", selected_name="0", gameplay_name="0"))
            inputs["references"].append(dict(target=a, source=source, operand=address))
            inputs["pointers"].append(dict(target=a, storage=address))
        for i, a in enumerate(DEAL_LABELS):
            owner, slot = slots[a]
            inputs["bases"].append(dict(base="GameCore::Diplomacy::Deal::Item::Instance", derived=owner))
            inputs["slots"].append(dict(target=a, owner=owner, slot=slot, address_point=hex(i * 256)))
            inputs["pointers"].append(dict(target=a, storage=hex(i * 256 + 0x70)))
        for a, operations in {
            "0x2caa630": [("0x2caa697", "*%r13")],
            "0x2c6e450": [("0x2c6e457", "*%rax")],
            "0x2c6d2d0": [(site, "*0x58(%rax)") for site in ("0x2c6d300", "0x2c6d344", "0x2c6d3be")],
            "0x2c6f830": [("0x2c6f858", "*0x18(%rax)"), ("0x2c6f865", "*0x18(%rax)"),
                          ("0x2c6f8f1", "*0x30(%rax)"), ("0x2c6f920", "*0x18(%rax)"),
                          ("0x2c6f997", "*0x30(%rax)"), ("0x2c6f9cb", "*0x30(%rax)")],
        }.items():
            inputs["indirect"].extend(dict(source=a, site=site, operand=op) for site, op in operations)
        with patch("runtime_worklist.read", lambda name: inputs.get(name, [])):
            def check():
                return external_accessors(scope, callers, outgoing)
            self.assertEqual(set(check()), OWNER_LABELS.keys() | DEAL_LABELS.keys())
            self.assertEqual(len(check()), 14)
            for name in inputs:
                with patch.dict(inputs, {name: []}):
                    self.assertTrue(DEAL_LABELS.keys().isdisjoint(check()))
            for a in OWNER_LABELS.keys() | DEAL_LABELS.keys():
                with patch.dict(callers, {a: {"other"}}):
                    self.assertNotIn(a, check())
                with patch.dict(inputs, lua_mentions=[dict(method=split_method(signatures[a])[1])]):
                    self.assertNotIn(a, check())
            with patch.dict(inputs, references=inputs["references"] + [dict(target="0x2ce5070", source="x", operand="y")]):
                self.assertNotIn("0x2c15960", check())
            outgoing["0x286e5d0"] = [("jmp", "0x2b31a90")]
            self.assertNotIn("0x286e5d0", check())

    def test_external_accessors_only_remove_standalone_unvisited_leads(self):
        a, b = "0x2c7b570", "0x2c6e450"
        scope = {a: dict(symbol="A::GetInterfaceId()"), b: dict(symbol="B::GetValueTypeNameID()")}
        inputs = dict(unvisited=[dict(rva=a, role="game-access", category="access-adapter", callers=""),
                                 dict(rva=b, role="access-or-adapter", category="access-adapter", callers="")])
        excluded = {a: "interface-guid", b: "deal-label"}
        with patch("runtime_worklist.read", lambda name, *args: inputs.get(name, [])), \
             patch("runtime_worklist.table") as audit:
            work = {}
            expand(work, scope, set(), external=excluded)
            self.assertFalse(work)
            self.assertEqual({r[0]: r[2] for r in audit.call_args.args[-1]}, excluded)
            inputs["sampling"] = [dict(rva=a, candidate="1", finding="observed")]
            inputs["lua_review"] = [dict(rva=b, role="game-access", mode="current", depth="0", binding="X", path=b)]
            expand(work, scope, set(), external=excluded)
            self.assertEqual((work[a][0], work[b][0]), ("sample", "lua"))

    def test_template_names(self):
        self.assertEqual(split_method("unsigned long A::B::Get<T::Container<T::Item> >(int) const"),
                         ("A::B", "Get<T::Container<T::Item> >"))
        self.assertEqual(split_method("A::Vector<T::Item>& A::Queue<T::Item, 4>::Pop()"),
                         ("A::Queue<T::Item, 4>", "Pop"))

    def test_expansion_strength_overlap_and_helpers(self):
        scope = {"a": {"symbol": "A::f()"}, "b": {"symbol": "A::f()::$_1::operator()()"},
                 "c": {"symbol": "B::f()"}, "d": {"symbol": "B::g()"},
                 "e": {"symbol": "B::h()"}}
        def path(a, family, confidence):
            return dict(rva=a, root="r", depth="1", path="r " + a, role="other-body",
                        family=family, confidence=confidence, evidence="direct", cause="outside")
        inputs = {
            "symbols": [dict(rva="a", **scope["a"])],
            "sampling_expansion": [path("a", "team", "review"), path("b", "city", "conditional"),
                                   path("c", "team", "review"), path("d", "player", "review"),
                                   path("e", "queue", "stock-path")],
            "unvisited": [dict(rva="a", role="other-body", category="behavior-review")],
            "lua_review": [dict(rva="c", mode="all", path="c", depth="0", role="game-access")],
        }
        work = {"d": ("dlc",)}
        with patch("runtime_worklist.read", lambda name, *args: inputs.get(name, [])), \
             patch("runtime_worklist.table") as audit:
            details = expand(work, scope, set())
        self.assertEqual({a: row[0] for a, row in work.items()},
                         {"a": "class-conditional", "c": "class-review", "d": "dlc",
                          "e": "class-stock-path"})
        self.assertEqual(work["a"][6], "direct / r b")
        self.assertEqual(details["a"][8:10], ("city,team", "conditional"))
        self.assertEqual(details["c"][3], "all")
        self.assertEqual(details["d"][8], "player")
        self.assertEqual(sum(r[-1] for r in audit.call_args.args[-1]), 5)

    def test_nested_homes(self):
        with TemporaryDirectory() as d, patch("runtime_worklist.ROOT", Path(d)):
            for folder, kind in (("src", "pending"), ("tests", "test")):
                path = Path(d) / folder / "Npc/Tree.cpp"
                path.parent.mkdir(parents=True)
                path.write_text(f"  // XP2 {kind} 0xa\n")
            self.assertEqual(homes({"0xa"}, {}), {"0xa": ("src/Npc/Tree.cpp", "tests/Npc/Tree.cpp", "pending")})
            with self.assertRaisesRegex(ValueError, "mixed scaffold"):
                homes({"0xa"}, {"0xa": set()})
            path.write_text("")
            with self.assertRaisesRegex(ValueError, "incomplete"):
                homes({"0xa"}, {})

    def test_partial_homes(self):
        with TemporaryDirectory() as d, patch("runtime_worklist.ROOT", Path(d)):
            for folder in ("src", "include", "tests"):
                (Path(d) / folder).mkdir()
            (Path(d) / "src/Control.cpp").write_text("// Linux XP2 RVA 0xA, 0xb\nvoid control() {}\n")
            (Path(d) / "include/Tree.hpp").write_text("// Linux XP2 RVA 0xc\ninline void update() {}\n")
            (Path(d) / "tests/Tree.cpp").write_text("void Control() {}\n")
            partials = {"0xa": {"tests/Tree.cpp Control"}, "0xc": {"tests/Missing.cpp Update"},
                        "0xd": {"tests/Tree.cpp Control"}}
            # The tag alone (b) and the record alone (d) cannot establish a partial home.
            self.assertEqual(homes({"0xa", "0xb", "0xc", "0xd"}, partials), {
                "0xa": ("src/Control.cpp", "tests/Tree.cpp", "partial"),
                "0xc": ("include/Tree.hpp", "", "partial"),
            })
            (Path(d) / "src/Other.cpp").write_text("// Linux XP2 RVA 0xa\nvoid other() {}\n")
            with self.assertRaisesRegex(ValueError, "ambiguous partial definition"):
                homes({"0xa"}, partials)

    def test_usage_ranking(self):
        files = ["portugal/data/portugal_leaders.xml", "expansion1/data/x.xml",
                 "portugal/data/portugal_gameeffects_mode.xml", "nubiascenario/data/x.xml"]
        self.assertEqual(tuple(map(tier, files)), TIERS[1:])


if __name__ == "__main__":
    unittest.main()
