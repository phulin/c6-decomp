import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

from member_access import fields, recover
from instantiate import factories, instances, member_signatures, occurrence_factories, signal_slots, stream_helpers, type_conversions
from migrate import linkage_at, publish, rejected, transplant, unique_by_address
from progress import destructor_pairs, register, sites


class MigrationTest(unittest.TestCase):
    def test_unambiguous_source_and_native_linkage(self):
        entries = [(1, "f"), (1, "g"), (2, "h"), (1, "i")]
        self.assertEqual(unique_by_address(entries), {2: "h"})
        method = dict(linkage="D2", linkages=["D2", "D0"])
        self.assertEqual(linkage_at(method, {"D0"}), "D0")
        self.assertIsNone(linkage_at(method, {"D1"}))

    def test_observed_template_signatures(self):
        name = "GameCore::IndexList<Callback, List, &Get, void>"
        get = dict(kind="method", name="operator[]", type="int (*&)(int)", const=False,
                   rvas=[1], params=[dict(type="int")])
        record = dict(name=name, members=[get, dict(get, artificial=True, name="operator="),
                                         dict(get, rvas=[], name="Reset"), get])
        result, = member_signatures([record])
        self.assertEqual(result["functions"], [f"auto {name}::operator[](int) -> int (*&)(int);"])

    def test_allocator_instantiates_observed_shared_pointer_overloads(self):
        target = "std::__1::shared_ptr<GameEffects::IRequirementSet>"
        owner = f"GameEffects::Memory::Allocator<{target} >"
        construct = dict(kind="method", name=f"construct<{target}, const {target} &>", type="void",
                         rvas=[0x244fe60], const=False,
                         params=[dict(type=target + " *"), dict(type="const " + target + " &")])
        default = dict(construct, name="Allocator", type="", params=[])
        record = dict(name=owner, members=[construct, default])
        result, = member_signatures([record])
        self.assertEqual(result["functions"], [
            f"{owner}::Allocator();",
            f"void {owner}::{construct['name']}({target} *, const {target} &);"])

    def test_allocator_rebind_and_size_alias(self):
        owner = "GameEffects::Memory::Allocator<unsigned int>"
        source = "const GameEffects::Memory::Allocator<GameEffects::IModifier> &"
        convert = dict(kind="method", name="Allocator<GameEffects::IModifier>", type="void",
                       const=False, rvas=[1], params=[dict(type=source)])
        allocate = dict(convert, name="allocate", type=owner + "::pointer",
                        params=[dict(type="size_type"), dict(type="const void *")])
        record = dict(name=owner, members=[convert, allocate])
        factory = dict(record, name="GameEffects::Memory::Allocator<GameEffects::Effects::AddFavor>")
        result, = member_signatures([record, factory])
        self.assertEqual(result["functions"], [
            f"{owner}::Allocator({source});",
            f"{owner}::pointer {owner}::allocate(std::size_t, const void *);"])

    def test_concrete_argument_processor_instantiates_observed_templates_only(self):
        name = "GameEffects::ArgumentProcessor"
        rows = "GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>"
        lookup = dict(kind="method", name=f"GetDefinitionIndex<{rows}>", type="uint32_t",
                      const=True, rvas=[1], params=[dict(type=t) for t in (
                          name + "::ArgumentName", f"const {rows} &", "uint32_t")])
        record = dict(name=name, members=[lookup, dict(lookup, name="GetStringValue"),
                                         dict(lookup, name=f"GetDefinitionHash<{rows}>", rvas=[])])
        with TemporaryDirectory() as work:
            root = Path(work)
            for file in ("coverage", "instances", "free-functions"):
                (root / (file + ".jsonl")).touch()
            building = root / "include/GameCore/Definition/Building.hpp"
            building.parent.mkdir(parents=True)
            building.touch()
            entry, = member_signatures([record])
            (root / "member-instances.jsonl").write_text(json.dumps(entry))
            (unit, source), = instances(root)
            self.assertEqual(unit, "ArgumentProcessor_0")
            self.assertIn('#include "GameCore/Definition/Building.hpp"', source)
            self.assertIn('#include "GameEffects/ArgumentProcessor.inl"', source)
            self.assertEqual(source.count("template "), 1)
            self.assertIn(f"template uint32_t {name}::GetDefinitionIndex<{rows}>(", source)

    def test_ai_lua_receivers_keep_other_wrapper_batches_stable(self):
        owner = "GameCore::Lua::ScopedInstance"
        types = [f"{owner}<GameCore::Lua::IUnit, GameCore::Unit::Instance>",
                 f"{owner}<GameCore::Lua::IAiMilitary, GameCore::AI::Military>"]
        member = dict(kind="method", name="GetInstance", const=False, rvas=[1],
                      type="void *", params=[dict(type="lua_State *"), dict(type="int")])
        records = [dict(name=t, members=[member]) for t in types]
        with TemporaryDirectory() as work:
            root = Path(work)
            for file in ("coverage", "free-functions"):
                (root / (file + ".jsonl")).touch()
            (root / "instances.jsonl").write_text("".join(
                json.dumps(dict(name=t, owner=owner)) + "\n" for t in types))
            (root / "member-instances.jsonl").write_text("".join(
                json.dumps(row) + "\n" for row in member_signatures(records)))
            batches = dict(instances(root))
            self.assertIn(types[0], batches["ScopedInstance_0"])
            self.assertNotIn(types[1], batches["ScopedInstance_0"])
            self.assertIn(types[1], batches["ScopedInstance_AI_0"])

    def test_cache_nodes_use_the_observed_payload_constructor(self):
        node = "GameCore::Cache::BlockAllocatorEventStreamNodePolicy"
        payload = "GameCore::Cache::District::EventStream::Entry"
        owner = f"{node}<{payload}>"
        copy = dict(kind="method", name="BlockAllocatorEventStreamNodePolicy", type="",
                    const=False, params=[dict(type=f"const {payload} &")], rvas=[0x2726520])
        record = dict(name=owner, members=[copy, dict(copy, rvas=[], params=[])])
        ai = dict(record, name=owner.replace("::District::", "::PlayerAi::"))
        result, = member_signatures([record, ai])
        self.assertEqual(result["functions"], [
            f"{owner}::BlockAllocatorEventStreamNodePolicy(const {payload} &);"])

    def test_const_value_getter_preserves_scalar_type(self):
        getter = dict(type="const int", params=[], static=False, const=True)
        code = ("mov eax,DWORD PTR [rdi+0x4]", "ret")
        self.assertEqual(recover(getter, code, [(4, "id", "int", False)], {}), "return id;")
        self.assertIsNone(recover(getter, code, [(4, "id", "uint", False)], {}))
        pointer = dict(getter, type="const int *")
        self.assertIsNone(recover(pointer, ("mov rax,QWORD PTR [rdi]", "ret"),
                                  [(0, "ptr", "int *", False)], {}))

    def test_tracked_access_and_direct_store(self):
        field = dict(kind="field", offset=32, type="FAutoVariable<int, A>", name="m_count")
        value = dict(type="int", offset=16)
        members = list(fields(dict(members=[field]), {field["type"]: value}))
        get = dict(type="int", params=[], static=False, const=True)
        code = ("mov eax,DWORD PTR [rdi+0x30]", "ret")
        self.assertEqual(recover(get, code, members, {}), "return m_count.get();")
        self.assertIsNone(recover(get, code, members + members, {}))
        self.assertIsNone(recover(get, code + ("ret",), members, {}))
        put = dict(type="void", params=[dict(type="int")], static=False, const=False)
        store = ("mov DWORD PTR [rdi+0x30],esi", "ret")
        self.assertIsNone(recover(put, store, members, {}))
        direct = [(48, "m_count", "int", False)]
        self.assertEqual(recover(put, store, direct, {}), "this->m_count = value;")
        self.assertIsNone(recover(put, store, [(48, "ptr", "int *", False)], {}))

    def test_slot_instances_use_dwarf_receiver_types_and_declaration_homes(self):
        with TemporaryDirectory() as work:
            root = Path(work)
            (root / "include").mkdir()
            (root / "include/Owner.hpp").touch()
            owner = "GameCore::City::Owner"
            pointer = dict(name=f"GameCore::Message::Slot<{owner}, void>", rvas=[1],
                           decl=f"std::__1::function<void ()> Slot<{owner}, void>({owner} *, void ({owner}::*)());")
            reference = dict(name=f"GameCore::Message::Slot<{owner}, {owner}, void>", rvas=[2],
                             decl=f"std::__1::function<void ()> Slot<{owner}, {owner}, void>({owner} &, void ({owner}::*)());")
            file = root / "free-functions.jsonl"
            rows = [pointer, reference, pointer, dict(pointer, rvas=[]), dict(pointer, name="other")]
            file.write_text("".join(json.dumps(row) + "\n" for row in rows))
            (name, source), = signal_slots(root, {owner: "Owner.hpp"})
            self.assertEqual(name, "MessageSlot_0")
            self.assertIn('#include "Owner.hpp"', source)
            self.assertIn('#include "GameCore/Message/Functions.inl"', source)
            self.assertEqual(source.count("template std::function"), 2)
            self.assertIn(owner + " &", source)
            self.assertIn(owner + " *", source)
            file.write_text(json.dumps(dict(pointer, decl="void Other();")))
            with self.assertRaises(ValueError):
                list(signal_slots(root, {}))

    def test_hash_id_conversions_require_observed_matching_signatures(self):
        with TemporaryDirectory() as work:
            root = Path(work)
            file = root / "free-functions.jsonl"
            row = dict(name="GameCore::Types::GetIndexT<GameCore::UnitTypes>", rvas=[1],
                       decl="GameCore::UnitTypes GetIndexT<GameCore::UnitTypes>(GameCore::HashID hID);")
            rows = [row, row, dict(row, rvas=[], decl="unobserved")]
            file.write_text("".join(json.dumps(item) + "\n" for item in rows))
            (name, source), = type_conversions(root)
            self.assertEqual(name, "TypeConversion_0")
            self.assertEqual(source.count("template GameCore::UnitTypes GetIndexT<GameCore::UnitTypes>"), 1)
            file.write_text(json.dumps(dict(row, decl=row["decl"].replace("HashID", "PlayerTypes"))))
            with self.assertRaises(ValueError):
                list(type_conversions(root))

    def test_stream_helpers_retain_observed_types_and_declaration_homes(self):
        with TemporaryDirectory() as work:
            root = Path(work)
            (root / "include").mkdir()
            (root / "include/Owner.hpp").touch()
            value = "GameCore::Game::GreatPeople::TimelineEntry"
            args = f"{value}, GameCore::Definition::Collection"
            decl = (f"bool ReadIndexHashArray<{args}>(Serialization::IStream & stream, "
                    f"{value} * values, const GameCore::Definition::Collection & rows);")
            helper = dict(name=f"Serialization::ReadIndexHashArray<{args}>", decl=decl, rvas=[1])
            file = root / "free-functions.jsonl"
            rows = [helper, helper, dict(helper, rvas=[], decl="unaddressed"),
                    dict(helper, name="Serialization::ReadVersioned<int, int>")]
            file.write_text("".join(json.dumps(row) + "\n" for row in rows))
            (name, source), = stream_helpers(root, {value: "Owner.hpp"})
            self.assertEqual(name, "StreamHelpers_0")
            self.assertIn('#include "Owner.hpp"', source)
            self.assertIn('#include "Serialization/Array.inl"', source)
            self.assertEqual(source.count("template "), 1)
            self.assertIn("template " + decl, source)
            file.write_text(json.dumps(dict(helper, decl="bool ReadIndexHashArray<int>(); void Other();")))
            with self.assertRaises(ValueError):
                list(stream_helpers(root, {}))

    def test_npc_slots_and_index_hash_arrays_use_separate_batches(self):
        with TemporaryDirectory() as work:
            root = Path(work)
            owner = "GameCore::AI::UnitInfo"
            (root / "include").mkdir()
            (root / "include/UnitInfo.hpp").touch()
            homes = {owner: "UnitInfo.hpp"}
            slot = f"Slot<{owner}, void>"
            reader = f"ReadIndexHashArray<{owner}, Rows>"
            rows = [
                dict(name="GameCore::Message::" + slot, rvas=[1],
                     decl=f"std::__1::function<void ()> {slot}({owner} *, void ({owner}::*)());"),
                dict(name="Serialization::" + reader, rvas=[2],
                     decl=f"bool {reader}(Serialization::IStream & stream, {owner} * values, const Rows & rows);"),
                dict(name=f"Serialization::ReadVersioned<{owner}>", rvas=[3], decl="unrelated"),
            ]
            (root / "free-functions.jsonl").write_text("".join(json.dumps(r) + "\n" for r in rows))
            (name, source), = signal_slots(root, homes)
            self.assertEqual(name, "AIMessageSlot_0")
            self.assertIn(slot, source)
            (name, source), = stream_helpers(root, homes)
            self.assertEqual(name, "AIStreamHelpers_0")
            self.assertIn('#include "UnitInfo.hpp"', source)
            self.assertIn(reader, source)

    def test_stream_helpers_select_only_direct_index_list_operands(self):
        with TemporaryDirectory() as work:
            root = Path(work)
            args = "int, Rows, &GameCore::Definitions::GetRows"
            operand = f"GameCore::IndexList<{args}, void>"
            rows = []
            for op, stream, cv in ((">>", "IStream", ""), ("<<", "OStream", "const ")):
                stream = "Serialization::" + stream
                name = f"operator{op}<{args}>"
                decl = f"{stream} & {name}({stream} & s, {cv}{operand} & values);"
                rows.append(dict(name="Serialization::" + name, decl=decl, rvas=[1]))
                nested = decl.replace(operand, f"Vector<{operand}>")
                rows.append(dict(name=f"Serialization::operator{op}<{operand}>", decl=nested, rvas=[2]))
            (root / "free-functions.jsonl").write_text("".join(json.dumps(row) + "\n" for row in rows))
            (_, source), = stream_helpers(root, {})
            self.assertIn('#include "GameCore/IndexList.inl"', source)
            self.assertIn('#include "GameCore/Definitions/Functions.hpp"', source)
            self.assertEqual(source.count("template "), 2)
            for row in rows[::2]:
                self.assertIn("template " + row["decl"], source)

    def test_index_list_copies_are_emitted_through_observed_callers(self):
        with TemporaryDirectory() as work:
            root = Path(work)
            operand = "GameCore::IndexList<int, Rows, &GameCore::Definitions::GetRows, void>"
            variable = f"FAutoVariable<{operand}, GameCore::Player::Instance>"
            read = f"ReadVersioned<{operand}, const {operand} &>"
            copy = f"CopyAssignmentDo<{operand}, {variable} >"
            rows = [
                dict(name="Serialization::" + read, rvas=[1], decl=(
                    f"Serialization::IStream & {read}(Serialization::IStream & in, "
                    f"{operand} & data, int version, int && required, const {operand} & initData);")),
                dict(name=copy, rvas=[2], decl=(
                    f"void {copy}({variable} & dst, const {operand} & rhs, std::__1::true_type);"))]
            file = root / "free-functions.jsonl"
            file.write_text("".join(json.dumps(row) + "\n" for row in rows + rows))
            batches = dict(stream_helpers(root, {}))
            self.assertEqual(set(batches), {"IndexListStreams_0", "IndexListAssignments_0"})
            streams = batches["IndexListStreams_0"]
            self.assertIn('#include "Serialization/FieldStreams.inl"', streams)
            self.assertIn("namespace Serialization {", streams)
            self.assertEqual(streams.count("template " + rows[0]["decl"]), 1)
            assignments = batches["IndexListAssignments_0"]
            self.assertNotIn("namespace Serialization", assignments)
            self.assertIn('#include "FAutoVariableAccess.inl"', assignments)
            self.assertEqual(assignments.count("template " + rows[1]["decl"].replace("std::__1::", "std::")), 1)

    def test_occurrence_factories_instantiate_entry_points_only(self):
        owner = "GameCore::Game::Gossip::OccurrenceInstance"
        name = owner + "<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_KUDOS>"
        methods = occurrence_factories({name: owner, "Other<int>": "Other"})
        instance = name.replace("GameCore::GOSSIP_", "GameCore::GossipTypes::GOSSIP_")
        self.assertEqual(methods.splitlines(), [
            f"template {instance}* {instance}::Create(GameCore::PlayerTypes);",
            f"template GameCore::Game::Gossip::Occurrence* {instance}::CreateBase();",
            f"template GameCore::GossipTypes {instance}::GetInstanceType();",
        ])

    def test_factory_instance(self):
        with TemporaryDirectory() as work:
            root = Path(work)
            header = root / "include/GameEffects/Effects/Sample.hpp"
            header.parent.mkdir(parents=True)
            header.touch()
            data = dict(owner="GameEffects::AutoRegister",
                        name="GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, "
                             "GameEffects::Factories::EffectFactory<GameEffects::Effects::Sample> >")
            file = root / "instances.jsonl"
            file.write_text(json.dumps(data) + "\n")
            (name, source), = factories(root)
            self.assertEqual(name, "EffectFactory_0")
            self.assertIn('#include "GameEffects/Effects/Sample.hpp"', source)
            self.assertIn("template class " + data["name"] + ";", source)
            file.write_text(file.read_text().replace("IModifierEffectFactory", "IRequirementFactory"))
            with self.assertRaises(ValueError):
                list(factories(root))

    def test_standalone_requirement_keeps_other_factory_batches_stable(self):
        with TemporaryDirectory() as work:
            root = Path(work)
            headers = root / "include/GameEffects/Requirements"
            headers.mkdir(parents=True)
            rows = []
            for leaf in ("First", "PlotImprovedResourceClassTypeMatches", "Third"):
                (headers / (leaf + ".hpp")).touch()
                name = ("GameEffects::AutoRegister<GameEffects::IRequirementFactory, "
                        f"GameEffects::Factories::RequirementFactory<GameEffects::Requirements::{leaf}> >")
                rows.append(json.dumps(dict(owner="GameEffects::AutoRegister", name=name)))
            (root / "instances.jsonl").write_text("\n".join(rows))
            batches = dict(factories(root, batch_size=2))
            self.assertEqual(set(batches), {"RequirementFactory_0", "RequirementFactory_1"})
            self.assertIn("Requirements::First", batches["RequirementFactory_0"])
            self.assertIn("Requirements::Third", batches["RequirementFactory_1"])
            self.assertNotIn("PlotImprovedResourceClassTypeMatches", "".join(batches.values()))

    def test_diagnostics_attribute_to_correct_body(self):
        lines = {"/a.cpp": {5: "0x1", 10: "0x2"}}
        log = "/a.cpp:1:1: error: prelude\n/a.cpp:9:2: error: one\n/a.cpp:10:3: error: two\n"
        self.assertEqual(rejected(log, lines), {"0x1": "one", "0x2": "two"})

    def test_limited_signature_changes(self):
        native = dict(owner="N::Handler", name="Create", type="N::Handler *", static=True, params=[])
        ast = dict(native, kind="method", body_simulation=[])
        row = dict(owner="N::Handler", native=native, ast=[ast], signature="mismatch")
        self.assertEqual(transplant(row, "{ return std::make_unique<Handler>(); }"),
                         "{ return new Handler(); }")
        self.assertIsNone(transplant(row, "{ return std::make_unique<Other>(); }"))
        self.assertIsNone(transplant(row, "{ return std::make_unique<Handler>(1); }"))

    def test_yield_expansion(self):
        native = dict(owner="GameCore::AI::Production", name="InitializeData", static=False)
        ast = dict(native, kind="method", body_simulation=["Simulation"])
        row = dict(owner=native["owner"], native=native, ast=[ast], signature="mechanical")
        body = "{ return Simulation::YieldAnalysis::Initialize(args, &Data::amount, &Data::yield); }"
        code = transplant(row, body)
        self.assertIn("data->amount = amount;", code)
        self.assertIn("data->yield = static_cast<YieldTypes>(yield);", code)
        self.assertNotIn("Simulation", code)
        self.assertIsNone(transplant(row, body.replace("&Data::yield", "&Wrong::yield")))

    def test_pair_only_confirmed_destructors(self):
        original = {"0x1": {"_ZN1AD1Ev", "_ZN1AD2Ev"}, "0x2": {"_ZN1AD0Ev"},
                    "0x3": {"_ZN1BD0Ev"}}
        strong = {"_ZN1AD2Ev", "_ZN1AD0Ev", "_ZN1BD0Ev"}
        direct = {"0x1": "src/A.cpp"}
        self.assertEqual(list(destructor_pairs(direct, original, strong)), [("0x2", "0x1")])
        self.assertFalse(list(destructor_pairs(direct, original, {"_ZN1AD0Ev"})))

    def test_explicit_entry_point(self):
        with TemporaryDirectory() as work:
            root = Path(work)
            table = root / "data/ports.tsv"
            table.parent.mkdir()
            table.write_text("rva\toutput\tevidence\tlinkage\n")
            direct = {"0x1": "src/A.cpp"}
            original = {"0x1": {"_ZN1AD0Ev"}}
            self.assertEqual(register(root, direct, original, {"_ZN1AD2Ev"}, True), 0)
            self.assertEqual(register(root, direct, original, {"_ZN1AD0Ev"}, True), 1)
            with self.assertRaises(ValueError):
                register(root, direct, original, {"_ZN1AD2Ev"}, False)

    def test_publication_preserves_work_and_rejects_duplicates(self):
        with TemporaryDirectory() as work:
            root = Path(work)
            out, dest = root / "stage", root
            path = Path("src/A.cpp")
            for folder in (out, dest):
                (folder / "src").mkdir(parents=True)
            (dest / path).write_text('#include "A.hpp"\n\n// Linux XP2 RVA 0x1\nvoid A::f() {}\n')
            (out / path).write_text('#include "A.hpp"\n\n// Linux XP2 RVA 0x2\nvoid A::g() {}\n')
            item = dict(status="staged", rva="0x2", output="src/A.cpp", evidence="source", linkage="g")
            (out / "ports.jsonl").write_text(json.dumps(item) + "\n")
            publish(out, dest)
            self.assertIn("src/A.cpp", (dest / "data/ports.tsv").read_text())
            self.assertEqual((dest / path).read_text().count('#include "A.hpp"'), 1)
            self.assertEqual(sites(root)[0], {"0x1": "src/A.cpp", "0x2": "src/A.cpp"})
            with self.assertRaises(ValueError):
                publish(out, dest)
            with (dest / path).open("a") as file:
                file.write("// Linux XP2 RVA 0x2\n")
            with self.assertRaises(ValueError):
                sites(root)


if __name__ == "__main__":
    unittest.main()
