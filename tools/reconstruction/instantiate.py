"""Compile shared template definitions with XP2's observed concrete types."""
from collections import defaultdict
import json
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
            batch = entries[start:start + batch_size]
            includes = ['#include "GameEffects/AutoRegister.inl"',
                        f'#include "GameEffects/Factories/{key}.inl"']
            includes.extend(f'#include "{header}"' for header, name in batch)
            definitions = [f"template class {name};" for header, name in batch]
            yield f"{key}_{start // batch_size}", "\n".join(includes + [""] + definitions) + "\n"


FAMILIES = {
    "GameCore::Message::SignalBase::ProtoSignal": (
        "GameCore/Message/Signal.inl", "GameCore/Message/CollectorOr.inl",
        "GameCore/Message/SignalBase/CollectorDefault.inl", "GameCore/Player/Signals.inl",
        "FixedPointT.inl"),
    "GameCore::Cache::KeyedBlockContainer": (
        "Localization/String.hpp", "GameAttribute.hpp", "FixedPointT.inl",
        "GameCore/Cache/KeyedBlockContainer.inl",
        "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"),
    "GameCore::Game::Gossip::OccurrenceInstance": (
        "GameCore/Game/Gossip/OccurrenceInstance.inl", "String/BasicT.inl", "Types/ptr64.inl"),
    "GameCore::Definition::DefinitionCollection": (
        "GameCore/Definition/DefinitionCollection.inl",),
    "GameCore::Definition::DefinitionCollectionWithTypeIndex": (
        "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl",),
}


def instances(tree, batch_size=32):
    """Use recovered declaration homes, including nested classes in their owners."""
    yield from factories(tree, batch_size)
    with (tree / "coverage.jsonl").open() as stream:
        homes = {r["name"]: r["header"] for r in map(json.loads, stream) if r["header"]}
    groups = defaultdict(set)
    with (tree / "instances.jsonl").open() as stream:
        for row in map(json.loads, stream):
            if row["owner"] in FAMILIES:
                groups[row["owner"]].add(row["name"])
    for key, values in sorted(groups.items()):
        names = sorted(values)
        for start in range(0, len(names), batch_size):
            headers = set()
            definitions = []
            for name in names[start:start + batch_size]:
                if not re.fullmatch(r"[\w:,()&*<> ]+", name):
                    raise ValueError(f"invalid instance name {name}")
                name = name.replace("std::__1::", "std::")
                if key.endswith("::OccurrenceInstance"):
                    name = name.replace(", GameCore::GOSSIP_", ", GameCore::GossipTypes::GOSSIP_")
                for token in re.findall(r"(?:\w+::)+\w+", name):
                    header = homes.get(token, token.replace("::", "/") + ".hpp")
                    if (tree / "include" / header).is_file():
                        headers.add(header)
                definitions.append(f"template class {name};")
                if key.endswith("::ProtoSignal"):
                    signal = name.replace("SignalBase::ProtoSignal<", "Signal<", 1)
                    definitions.append(f"template class {signal};")
            lines = [f'#include "{path}"' for path in sorted(headers)]
            lines.extend(f'#include "{path}"' for path in FAMILIES[key])
            yield f"{key.split('::')[-1]}_{start // batch_size}", "\n".join(lines + [""] + definitions) + "\n"
