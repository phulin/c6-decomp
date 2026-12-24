"""Compile shared template definitions with XP2's observed concrete types."""
from collections import defaultdict
import json
from pathlib import Path
import re

REGISTRATION = re.compile(
    r"GameEffects::AutoRegister<GameEffects::(I\w+Factory), "
    r"GameEffects::Factories::(\w+Factory)<(GameEffects::\w+::\w+)> ?>")
FACTORIES = {
    "CollectionFactory": "IModifierCollectionFactory",
    "EffectFactory": "IModifierEffectFactory",
    "RequirementFactory": "IRequirementFactory",
    "RequirementSetFactory": "IRequirementSetFactory",
}


def factories(tree, batch_size=32):
    """Force compilation through AutoRegister without constructing global objects."""
    groups = defaultdict(set)
    with (tree / "instances.jsonl").open() as stream:
        for row in map(json.loads, stream):
            if row["owner"] != "GameEffects::AutoRegister":
                continue
            match = REGISTRATION.fullmatch(row["name"])
            if not match or FACTORIES.get(match[2]) != match[1]:
                raise ValueError(f"unexpected factory registration {row['name']}")
            header = match[3].replace("::", "/") + ".hpp"
            if not (tree / "include" / header).is_file():
                raise ValueError(f"missing concrete declaration {header}")
            groups[match[2]].add((header, row["name"]))
    for key, values in sorted(groups.items()):
        entries = sorted(values)
        for start in range(0, len(entries), batch_size):
            # The plot resource requirement instantiates its own factory (0x2642600).
            # Filter after batching so the other generated units keep their membership.
            batch = [(header, name) for header, name in entries[start:start + batch_size]
                     if header != "GameEffects/Requirements/PlotImprovedResourceClassTypeMatches.hpp"]
            if not batch:
                continue
            includes = ['#include "GameEffects/AutoRegister.inl"',
                        f'#include "GameEffects/Factories/{key}.inl"']
            includes.extend(f'#include "{header}"' for header, name in batch)
            definitions = [f"template class {name};" for header, name in batch]
            yield f"{key}_{start // batch_size}", "\n".join(includes + [""] + definitions) + "\n"


LUA_INSTANCES = ("ScopedInstance", "ScopedVirtualInstance", "StaticInstance", "StaticVirtualInstance")

FAMILIES = {
    "CoreComponent": ("CoreComponent.inl",),
    "Lua::Details::ToLuaAnalog": ("Lua/Details/Conversions.inl",),
    "GameCore::InitializeOnUse": ("GameCore/InitializeOnUse.inl",),
    "CoreComponentContainer": ("CoreComponentContainer.inl",),
    **{"GameCore::Lua::" + family: (f"GameCore/Lua/{family}.inl",) for family in LUA_INSTANCES},
    "GameCore::Lua::MethodWrapper": (
        "GameCore/Lua/ScopedVirtualInstance.inl", "GameCore/Lua/StaticInstance.inl",
        "GameCore/Lua/StaticVirtualInstance.inl"),
    "GameEffects::ArgumentProcessor": (
        "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl", "GameEffects/ArgumentProcessor.inl"),
    "GameEffects::Memory::Allocator": ("GameEffects/Memory/Allocator.inl",),
    "GameCore::AutoRegister": ("GameCore/Message/Handle.hpp", "GameCore/AutoRegister.inl"),
    "GameCore::GameSummary::AutoRegister": (
        "GameCore/Message/Handle.hpp", "GameCore/GameSummary/AutoRegister.inl"),
    "GameCore::Map::SparsePlotData": (
        "GameCore/IndexList.inl",
        "GameCore/Map/SparsePlotData.inl"),
    "GameCore::Pathfinder::NodeVector": ("GameCore/Pathfinder/NodeVector.inl",),
    "GameCore::ParentPtr": ("GameCore/ParentPtr.inl",),
    "GameCore::Optional": ("FixedPointT.inl", "String/BasicT.inl", "GameCore/Optional.inl"),
    "GameCore::Utilities::Queue": ("Functions.hpp", "GameCore/Utilities/Queue.inl",),
    "GameCore::Utilities::WeightedVector": (
        "FixedPointT.inl", "Serialization/Sequence.inl", "GameCore/Utilities/WeightedVector.inl"),
    "GameCore::Definition::DefinitionReferenceCollection": (
        "GameCore/Definition/DefinitionReferenceCollection.inl",),
    "GameCore::IndexList": (
        "GameCore/Player/CityID.hpp", "GameCore/Definitions/Functions.hpp", "GameCore/Definition/DefinitionCollection.inl",
        "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl",
        "FixedPointT.inl", "GameCore/IndexList.inl"),
    "GameCore::AI::RegionEvaluator": (
        "FixedPointT.inl", "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl",
        "GameCore/IndexList.inl", "GameCore/AI/RegionEvaluator.inl"),
    **{"GameCore::AI::BehaviorTree::" + family:
       ("GameCore/AI/BehaviorTree/SharedData.inl", "FixedPointT.inl")
       for family in ("BlackboardData", "BlackboardVector", "SharedData")},
    "GameCore::Message::SignalBase::ProtoSignal": (
        "GameCore/Message/Signal.inl", "GameCore/Message/CollectorOr.inl",
        "GameCore/Message/SignalBase/CollectorDefault.inl", "GameCore/Player/Signals.inl",
        "FixedPointT.inl"),
    "GameCore::Cache::BlockAllocatorEventStreamNodePolicy": (
        "GameCore/Optional.inl", "GameCore/Player/ComponentID.inl",
        "GameCore/Player/GovernmentSlot.hpp", "GameCore/Player/CityResource.hpp",
        "Localization/String.hpp", "GameAttribute.hpp", "FixedPointT.inl",
        "GameCore/IndexList.inl", "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"),
    "GameCore::Cache::KeyedBlockContainer": (
        "GameCore/Optional.inl", "GameCore/Player/ComponentID.inl",
        "GameCore/Player/GovernmentSlot.hpp", "GameCore/Player/CityResource.hpp",
        "GameCore/AI/SettleScoreInformation.hpp",
        "Localization/String.hpp", "GameAttribute.hpp", "FixedPointT.inl",
        "GameCore/Cache/KeyedBlockContainer.inl", "GameCore/Cache/EventStreamPolicy.inl",
        "GameCore/IndexList.inl", "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"),
    "GameCore::Definition::DefinitionCollection": (
        "GameCore/Definition/DefinitionCollection.inl",),
    "GameCore::Definition::DefinitionCollectionWithTypeIndex": (
        "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl",),
}


# These containers have type-dependent operations. A quest unique_ptr
# cannot use the copy initializer. Some queue elements have no equality
# operator. Instantiate only operations observed in XP2.
MEMBERS = {"GameCore::Lua::" + family for family in LUA_INSTANCES} | {
           "Lua::Details::ToLuaAnalog", "GameCore::AI::RegionEvaluator",
           "GameCore::Lua::MethodWrapper", "GameEffects::Memory::Allocator", "GameCore::IndexList",
           "GameCore::Cache::BlockAllocatorEventStreamNodePolicy",
           "GameCore::Utilities::Queue", "GameCore::Utilities::WeightedVector"}


def ai_event_pool(name):
    return "::Cache::AiGrandStrategic::" in name or "::Cache::PlayerAi::" in name


# Member templates on concrete owners have no class specialization in instances.jsonl.
MEMBER_TEMPLATES = {
    "GameEffects::ArgumentProcessor": ("GetDefinitionIndex<", "GetDefinitionHash<", "GetDefinitionIndices<"),
}


def member_signatures(records):
    for item in records:
        owner = item["name"]
        if owner not in MEMBER_TEMPLATES and (
                owner.partition("<")[0] not in MEMBERS or not owner.endswith(">")):
            continue
        if ai_event_pool(owner):
            continue
        allocator = owner.startswith("GameEffects::Memory::Allocator<")
        # The registration batches already emit allocators for the four factory families.
        if allocator and any("GameEffects::" + family + "::" in owner for family in (
                "Effects", "Requirements", "Collections", "RequirementSets")):
            continue
        functions = set()
        for m in item["members"]:
            if m["kind"] != "method" or not m.get("rvas"):
                continue
            if m.get("artificial"):
                # Only the observed IndexList special members are explicitly
                # defaulted and available for individual instantiation.
                if not owner.startswith("GameCore::IndexList<"):
                    continue
                params = [p["type"] for p in m["params"]]
                if not (m["name"] == "~IndexList" and not params or
                        m["name"] in ("IndexList", "operator=") and
                        params == [owner + " &&"]):
                    continue
            if owner in MEMBER_TEMPLATES and not m["name"].startswith(MEMBER_TEMPLATES[owner]):
                continue
            if m["name"].startswith("DoReset<"):
                # Instantiated by Reset, with the matching SFINAE overload.
                continue
            result = m["type"]
            args = ", ".join(p["type"] for p in m["params"])
            if allocator:
                # DWARF spells the nested size alias unqualified and gives
                # converting constructors a void result and template arguments.
                args = re.sub(r"(?<!::)\bsize_type\b", "std::size_t", args)
                if m["name"].startswith("Allocator<"):
                    functions.add(f"{owner}::Allocator({args});")
                    continue
            suffix = " const" if m["const"] else ""
            signature = f'{owner}::{m["name"]}({args}){suffix}'
            # References to function pointers need a trailing return type.
            if "(*&)" in result:
                signature = f"auto {signature} -> {result}"
            elif result:
                signature = result + " " + signature
            functions.add(signature + ";")
        yield dict(name=owner, functions=sorted(functions))


def spelling(name):
    return name.replace("std::__1::", "std::").replace(
        "String::BasicStringAlloc, ASCII", "Platform::StaticHeapAllocator<5, 0>, String::ASCII")


def signal_slots(tree, homes, batch_size=32):
    """Emit the original message adapters, including both receiver overloads."""
    declarations = set()
    ai_declarations = set()
    with (tree / "free-functions.jsonl").open() as stream:
        for row in map(json.loads, stream):
            if not row["name"].startswith("GameCore::Message::Slot<") or not row.get("rvas"):
                continue
            decl = spelling(row["decl"])
            if not re.fullmatch(r"std::function<[-\w:,()&*<> ]+> Slot<[-\w:,()&*<> ]+>\([-\w:,()&*<> ]+\);", decl):
                raise ValueError(f"unexpected message slot declaration {decl}")
            if row["name"].startswith("GameCore::Message::Slot<GameCore::AI::"):
                ai_declarations.add(decl)
            else:
                declarations.add(decl)
    # Keep existing batch membership stable when adding the NPC adapters.
    yield from slot_batches(tree, homes, declarations, batch_size, "MessageSlot")
    yield from slot_batches(tree, homes, ai_declarations, batch_size, "AIMessageSlot")


def slot_batches(tree, homes, declarations, batch_size, prefix):
    ordered = sorted(declarations)
    for start in range(0, len(ordered), batch_size):
        batch = ordered[start:start + batch_size]
        headers = set()
        for decl in batch:
            for token in re.findall(r"(?:\w+::)+\w+", decl):
                path = homes.get(token, token.replace("::", "/") + ".hpp")
                if (tree / "include" / path).is_file():
                    headers.add(path)
        lines = [f'#include "{path}"' for path in sorted(headers)]
        if any("FixedPointT<" in decl for decl in batch):
            lines.append('#include "FixedPointT.inl"')
        lines += ['#include "GameCore/Message/Functions.inl"', "", "namespace GameCore::Message {"]
        lines.extend("template " + decl for decl in batch)
        lines.append("} // namespace GameCore::Message")
        yield f"{prefix}_{start // batch_size}", "\n".join(lines) + "\n"


def type_conversions(tree, batch_size=32):
    """Instantiate the HashID conversion helpers observed in GameCoreTypes_Conversion.h."""
    declarations = set()
    with (tree / "free-functions.jsonl").open() as stream:
        for row in map(json.loads, stream):
            if not row.get("rvas"):
                continue
            match = re.fullmatch(r"GameCore::Types::(GetHashT|GetIndexT|GetNameT)<(GameCore::\w+)>",
                                 row["name"])
            if not match:
                continue
            method, value = match.groups()
            result = {"GetHashT": "uint", "GetIndexT": value, "GetNameT": "const char *"}[method]
            signature = f"{result} {method}<{value}>(GameCore::HashID"
            if not re.fullmatch(re.escape(signature) + r"(?: \w+)?\);", row["decl"]):
                raise ValueError(f"unexpected type conversion declaration {row['decl']}")
            declarations.add(signature + ");")
    ordered = sorted(declarations)
    for start in range(0, len(ordered), batch_size):
        lines = ['#include "GameCore/Types/Functions.inl"', "", "namespace GameCore::Types {"]
        lines.extend("template " + decl for decl in ordered[start:start + batch_size])
        lines.append("} // namespace GameCore::Types")
        yield f"TypeConversion_{start // batch_size}", "\n".join(lines) + "\n"


STREAM_HELPERS = {
    "HashToIndex", "IndexToHash", "ValidateHash", "ReadHashToIndex", "WriteIndexToHash",
    "ReadHashToIndexVersioned", "ReadIndexHashArray", "WriteIndexHashArray",
    "ReadIndexHashArrayVersioned", "ReadArrayVersioned",
}


def stream_helpers(tree, homes, batch_size=32):
    """Instantiate the collection and array helpers recorded in Serialization_Helpers.h."""
    declarations = set()
    ai_arrays = set()
    # Recover the concrete vector streams from their original DWARF signatures.
    # Instantiate only recovered addresses. The pair operators and writer
    # functors are emitted by those vector streams.
    sequence = Path(__file__).resolve().parents[2] / "native/src/Serialization/Sequence.inl"
    addresses = {int(a, 16) for a in re.findall(r"^// Linux XP2 RVA (0x[0-9a-f]+)", sequence.read_text(), re.M)}
    vectors = set()
    versioned = set()
    copies = set()
    # These FAutoVariable methods are the callers of implicit queue and
    # sparse plot assignments. Their reset paths use move assignment.
    containers = set()
    for instance in homes:
        if instance.startswith(("FAutoVariable<GameCore::Map::SparsePlotData<",
                                   "FAutoVariable<GameCore::Utilities::Queue<GameCore::CivicTypes,",
                                   "FAutoVariable<GameCore::Utilities::Queue<GameCore::TechTypes,")):
            name = spelling(instance)
            if not re.fullmatch(r"FAutoVariable<[\w:,<> &]+>", name):
                raise ValueError(f"unexpected synchronized container {name}")
            containers.add(f"void {name}::reset();")
    with (tree / "free-functions.jsonl").open() as stream:
        for row in map(json.loads, stream):
            if not row.get("rvas"):
                continue
            ai = "GameCore::AI::" in row["name"]
            if ai and not row["name"].startswith(("Serialization::ReadIndexHashArray<",
                                                  "Serialization::ReadIndexHashArrayVersioned<",
                                                  "Serialization::WriteIndexHashArray<")):
                continue
            # Clang 6 emits defaulted IndexList copies through their callers.
            # Instantiate the observed callers to preserve implicit deletion
            # of the copy operations on lists of move-only elements.
            if row["name"].startswith(("CopyAssignmentDo<GameCore::IndexList<",
                                       "CopyAssignmentDo<GameCore::Map::SparsePlotData<",
                                       "CopyAssignmentDo<GameCore::Utilities::Queue<")):
                decl = spelling(row["decl"])
                if not re.fullmatch(r"void CopyAssignmentDo<GameCore::[\w:,<> &]+>\("
                                    r"FAutoVariable<[\w:,<> &]+, std::true_type\);", decl):
                    raise ValueError(f"unexpected container assignment declaration {decl}")
                if "CopyAssignmentDo<GameCore::IndexList<" in decl:
                    copies.add(decl)
                else:
                    containers.add(decl)
                continue
            if not row["name"].startswith("Serialization::"):
                continue
            name = row["name"].removeprefix("Serialization::")
            decl = spelling(row["decl"])
            function = name.partition("<")[0]
            if name.startswith("ReadVersioned<GameCore::IndexList<"):
                if not re.fullmatch(r"Serialization::IStream & ReadVersioned<[\w:,<> &]+>\("
                                    r"Serialization::IStream & [\w:,<> &]+\);", decl):
                    raise ValueError(f"unexpected versioned IndexList declaration {decl}")
                versioned.add(decl)
                continue
            if (addresses.intersection(row["rvas"]) and
                    re.search(r"\(Serialization::[IO]Stream & \w+, (?:const )?(?:Types::Vector|eastl::vector)<", decl)):
                if not re.fullmatch(r"(?:Serialization::[IO]Stream & operator(?:<<|>>)|void SerializeToSequenceContainer)"
                                    r"<[\w:,<> &]+>\([\w:,<> &]+\);", decl):
                    raise ValueError(f"unexpected sequence declaration {decl}")
                vectors.add(decl)
                continue
            if name.startswith(("operator<<<", "operator>><")):
                # Other operators can contain an IndexList as a nested argument.
                if not re.search(r"\(Serialization::[IO]Stream & \w+, (?:const )?GameCore::IndexList<", decl):
                    continue
                prefix = r"Serialization::[IO]Stream & operator(?:<<|>>)"
            elif function in STREAM_HELPERS:
                prefix = r"(?:int|bool|uint|uint32|void) " + function
            else:
                continue
            if not re.fullmatch(prefix + r"<[\w:,<> &]+>\([\w:,<> &*]+\);", decl):
                raise ValueError(f"unexpected serialization helper declaration {decl}")
            if ai:
                ai_arrays.add(decl)
            else:
                declarations.add(decl)
    yield from stream_batches(tree, homes, ai_arrays, batch_size, "AIStreamHelpers", "Array")
    yield from stream_batches(tree, homes, declarations, batch_size, "StreamHelpers", "Array")
    yield from stream_batches(tree, homes, vectors, batch_size, "SequenceStreams", "Sequence")
    yield from stream_batches(tree, homes, versioned, batch_size, "IndexListStreams", "FieldStreams")
    yield from stream_batches(tree, homes, copies, batch_size, "IndexListAssignments", None)
    yield from stream_batches(tree, homes, containers, batch_size, "ContainerAssignments", None)


def stream_batches(tree, homes, declarations, batch_size, prefix, source):
    ordered = sorted(declarations)
    for start in range(0, len(ordered), batch_size):
        batch = ordered[start:start + batch_size]
        headers = {"uint32.hpp", "FixedPointT.inl", "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"}
        if prefix == "AIStreamHelpers":
            # The array readers also destroy temporary governor and belief records.
            headers.update(("Types/VectorLifetime.inl", "GameCore/Player/CityID.hpp",
                            "GameCore/AI/ModifierAnalyzer.hpp"))
        for decl in batch:
            for token in re.findall(r"(?:\w+::)+\w+", decl):
                path = homes.get(token, token.replace("::", "/") + ".hpp")
                if (tree / "include" / path).is_file():
                    headers.add(path)
            if "GameCore::IndexList<" in decl:
                headers.update(("GameCore/IndexList.inl", "GameCore/Definitions/Functions.hpp"))
        lines = [f'#include "{path}"' for path in sorted(headers)]
        if source:
            lines += [f'#include "Serialization/{source}.inl"', "", "namespace Serialization {"]
        elif prefix == "ContainerAssignments":
            lines[:0] = ['#include "FAutoVariable.inl"', '#include "GameCore/Map/SparsePlotData.inl"',
                         '#include "GameCore/Utilities/Queue.inl"']
        else:
            lines.insert(0, '#include "FAutoVariableAccess.inl"')
        lines.extend("template " + decl for decl in batch)
        if source:
            lines.append("} // namespace Serialization")
        yield f"{prefix}_{start // batch_size}", "\n".join(lines) + "\n"


def occurrence_factories(families):
    """Instantiate the factory entry points together as in Game_Gossip_OccurrenceHandlers.

    Instantiating the entire class first would emit the constructors before
    their first users and change the exception cleanup for operator new.
    """
    factories = []
    queries = []
    for name, owner in sorted(families.items()):
        if owner != "GameCore::Game::Gossip::OccurrenceInstance":
            continue
        if not re.fullmatch(r"[\w:,<> ]+", name):
            raise ValueError(f"invalid occurrence instance {name}")
        name = name.replace(", GameCore::GOSSIP_", ", GameCore::GossipTypes::GOSSIP_")
        factories.append(f"template {name}* {name}::Create(GameCore::PlayerTypes);")
        factories.append(f"template GameCore::Game::Gossip::Occurrence* {name}::CreateBase();")
        queries.append(f"template GameCore::GossipTypes {name}::GetInstanceType();")
    return "\n".join(factories + queries) + "\n"


def reflection_vectors(homes):
    """Emit the resize callers of the implicit reflection record operations."""
    # Linux XP2 resize(unsigned) instantiations, in image order. Clang
    # generates the special members through the vector's original operations.
    callers = (
        (0x27466b0, "GameCore::GameCulture::Reflection::CivicNode1"),
        (0x27474f0, "GameCore::DiplomaticRelations::Reflection::Constants1"),
        (0x2758310, "GameCore::GameGreatPeople::Reflection::TimelineEntry1"),
        (0x275e3a0, "GameCore::GameHistoryManager::Reflection::Moment1"),
        (0x2764730, "GameCore::GameNationalParks::Reflection::ParkData1"),
        (0x27670e0, "GameCore::GameReligion::Reflection::ReligionEntry1"),
        (0x276a1b0, "GameCore::GameTechs::Reflection::TechNode1"),
    )
    headers = ['#include "FixedPointT.inl"', '#include "String/BasicT.inl"']
    definitions = []
    for address, record in callers:
        if record in homes:
            headers.append(f'#include "{homes[record]}"')
            definitions.append(f"// Linux XP2 RVA {address:#x}")
            definitions.append(f"template void eastl::vector<{record}>::resize(unsigned int);")
    if definitions:
        yield "ReflectionVectors", "\n".join(headers + [""] + definitions) + "\n"


def game_effects_signal(name):
    # _GameEffects_XP2_All.cpp also owns the parameterless collection signal
    # (0x241b350) and the unit movement signal (0x243d170).
    return ("GameEffects::" in name or name.startswith((
        "GameCore::Message::SignalBase::ProtoSignal<void (),",
        "GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance *, "
        "const GameCore::PlotCoord &, const GameCore::PlotCoord &),")))


def effect_signal_members(name):
    """Emit the GameEffects signal members in their original dependency order."""
    # In the GameEffects unit Unlink precedes Dec_Ref (0x2439ff0 and
    # 0x243a030). Whole-class instantiation reverses them, leaving a
    # spurious terminate path in ~ProtoSignal at 0x241cef0.
    match = re.fullmatch(r"GameCore::Message::SignalBase::ProtoSignal<void \((.*)\), "
                         r"GameCore::Message::SignalBase::CollectorDefault<void> >", name)
    if not match:
        raise ValueError(f"Unexpected GameEffects signal signature {name}")
    link = name + "::SignalLink"
    callback = name + "::CallbackFunction"
    return (
        f"template void {link}::Unlink();",
        f"template void {link}::Dec_Ref();",
        f"template {name}::~ProtoSignal();",
        f"template {link}::SignalLink(const {callback}&);",
        f"template {link}::~SignalLink();",
        f"template void {link}::Inc_Ref();",
        f"template size_t {link}::AddBefore(const {callback}&);",
        f"template void {name}::EnsureRing();",
        f"template {name}::ProtoSignal({callback});",
        f"template GameCore::Message::Handle {name}::Subscribe({callback});",
        f"template bool {name}::Unsubscribe(GameCore::Message::Handle&);",
        f"template uint {name}::GetSubscriptionCount();",
        f"template void {name}::Dispatch({match[1]});",
    )


def instances(tree, batch_size=32):
    """Use recovered declaration homes, including nested classes in their owners."""
    yield from factories(tree, batch_size)
    with (tree / "coverage.jsonl").open() as stream:
        homes = {r["name"]: r["header"] for r in map(json.loads, stream) if r["header"]}
    yield from reflection_vectors(homes)
    yield from signal_slots(tree, homes, batch_size)
    yield from type_conversions(tree, batch_size)
    yield from stream_helpers(tree, homes, batch_size)
    with (tree / "member-instances.jsonl").open() as stream:
        methods = {row["name"]: row["functions"] for row in map(json.loads, stream)}
    groups = defaultdict(set)
    with (tree / "instances.jsonl").open() as stream:
        for row in map(json.loads, stream):
            if row["owner"] in FAMILIES:
                if row["owner"] in MEMBERS and not methods.get(row["name"]):
                    continue
                # Read-only blackboard observations cannot instantiate the
                # mutating operations of BlackboardVector<const T>.
                if row["owner"].startswith("GameCore::AI::BehaviorTree::") and "<const " in row["name"]:
                    continue
                groups[row["owner"]].add(row["name"])
    for owner in MEMBER_TEMPLATES:
        groups[owner].update(methods.get(owner, ()))
    # Keep NPC binding objects independent so their extra includes do not
    # affect the code generated for the other Lua translation units.
    batches = defaultdict(set)
    for key, values in groups.items():
        for value in values:
            npc = key.startswith("GameCore::Lua::") and "::AI::" in value
            # AI/Diplomatic.cpp (0x2070af0) and AI/Governors.cpp
            # (0x211a520) call a separately emitted fixed-point copy
            # constructor. The city and player yield lists see its body.
            if key == "GameCore::IndexList":
                npc = "::AI::" in value or "GetDiplomaticActionDefinitions" in value
            batches[key, npc].add(value)
    for (key, npc), values in sorted(batches.items()):
        names = sorted(values)
        for start in range(0, len(names), batch_size):
            headers = set()
            definitions = []
            for name in names[start:start + batch_size]:
                if key in MEMBER_TEMPLATES:
                    name = name.removesuffix(";")
                if not re.fullmatch(r"[\w:,()&*<> ]+", name):
                    raise ValueError(f"invalid instance name {name}")
                raw = name
                name = spelling(raw)
                # Lua wrapper enum types appear only in the member pointer signature.
                types = name
                if key == "GameCore::Lua::MethodWrapper":
                    types += " " + " ".join(methods[raw])
                for token in re.findall(r"(?:\w+::)+\w+", types):
                    header = homes.get(token, token.replace("::", "/") + ".hpp")
                    if (tree / "include" / header).is_file():
                        headers.add(header)
                if key in MEMBER_TEMPLATES:
                    definitions.append(f"template {name};")
                    continue
                if key in MEMBERS:
                    definitions.extend("template " + spelling(sig) for sig in methods[raw])
                    continue
                if key.endswith("::ProtoSignal") and game_effects_signal(name):
                    definitions.extend(effect_signal_members(name))
                else:
                    definitions.append(f"template class {name};")
                if key == "GameCore::Cache::KeyedBlockContainer":
                    # XP2 pairs each event pool with the policy that frees its nodes.
                    if not ai_event_pool(name):
                        definitions.append(f"template void GameCore::Cache::EventStreamPolicy::FreeNode({name}&, uint);")
                if key.endswith("::ProtoSignal"):
                    signal = name.replace("SignalBase::ProtoSignal<", "Signal<", 1)
                    definitions.append(f"template class {signal};")
            lines = [f'#include "{path}"' for path in sorted(headers)]
            lines.extend(f'#include "{path}"' for path in FAMILIES[key])
            # Lua_ICityGrowth.cpp (0x2ca5650) and Lua_ICityReligion.cpp
            # (0x2ca6370) own GetInstance alongside their GetTypeName bodies.
            if key in ("GameCore::Lua::ScopedInstance", "GameCore::Lua::MethodWrapper"):
                for city_type in ("Growth", "Religion"):
                    if f"GameCore/Lua/ICity{city_type}.hpp" not in headers:
                        continue
                    instance = f"GameCore::City::{city_type}"
                    owner = f"GameCore::Lua::ICity{city_type}"
                    signature = (f"template {instance} * GameCore::Lua::ScopedInstance<{owner}, "
                                 f"{instance}>::GetInstance(lua_State *, int, bool);")
                    if key == "GameCore::Lua::ScopedInstance":
                        definitions.remove(signature)
                    lines.append("extern " + signature)
            if key == "GameCore::IndexList" and npc:
                lines.append("extern template FixedPointT<8>::FixedPointT(const FixedPointT&);")
            stem = key.split("::")[-1]
            if key == "GameCore::GameSummary::AutoRegister":
                stem = "GameSummaryAutoRegister"
            if npc:
                stem += "_AI"
            yield f"{stem}_{start // batch_size}", "\n".join(lines + [""] + definitions) + "\n"
