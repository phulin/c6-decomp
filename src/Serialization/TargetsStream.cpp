#include "Serialization/TargetsStream.hpp"

#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "Serialization/Array.hpp"
#include "Serialization/CivKnowledgeStream.hpp"
#include "Serialization/Enums.hpp"
#include "Serialization/PlayerID.hpp"

namespace Serialization {
namespace {
namespace ai = GameCore::AI;
using Simulation::MessageStream::Read;
using Simulation::MessageStream::Write;
using Visibility = eastl::map<unsigned int, ai::ExplorationInfo>;

void version(std::istream& in, int expected) {
    int actual;
    Read(in, actual);
    if (actual != expected) throw std::invalid_argument("unsupported AI target record version");
}

const auto& targetTypes() {
    using GameCore::Context::Globals;
    if (!Globals::GetContext() || !Globals::GetDefinitions())
        throw std::invalid_argument("missing target definitions");
    return GameCore::Definitions::GetTargetTypeDefinitions();
}

void writeVisibility(OStream& stream, const Visibility& visibility) {
    Write(stream.bytes, std::uint32_t(visibility.size()));
    for (const auto& entry : visibility) {
        Write(stream.bytes, entry.first);
        stream << entry.second;
    }
}

void readVisibility(IStream& stream, Visibility& visibility) {
    visibility.clear();
    unsigned count;
    Read(stream.bytes, count);
    for (unsigned i = 0; i < count; ++i) {
        unsigned key;
        Read(stream.bytes, key);
        ai::ExplorationInfo cells(0);
        stream >> cells;
        visibility.emplace(key, cells);
    }
}
} // namespace

// Linux XP2 RVA 0x21a7720
OStream& operator<<(OStream& stream, const ai::AiTarget& target) {
    auto& out = stream.bytes;
    Write(out, 3);
    Write(out, int(target.TargetType));
    Write(out, target.Location);
    Write(out, target.TargetId);
    Write(out, target.TargetRange);
    Write(out, target.TargetPriority);
    Write(out, target.RefreshLocation);
    Write(out, target.RefreshPriority);
    Write(out, target.IsCurrentlyVisible);
    return stream;
}

// Linux XP2 RVA 0x21a77b0
IStream& operator>>(IStream& stream, ai::AiTarget& target) {
    auto& in = stream.bytes;
    version(in, 3);
    ReadEnum<int>(in, target.TargetType);
    Read(in, target.Location);
    Read(in, target.TargetId);
    Read(in, target.TargetRange);
    Read(in, target.TargetPriority);
    Read(in, target.RefreshLocation);
    Read(in, target.RefreshPriority);
    Read(in, target.IsCurrentlyVisible);
    return stream;
}

// Linux XP2 RVA 0x21a78b0
OStream& operator<<(OStream& stream, const ai::ExplorationInfo& cells) {
    Write(stream.bytes, 1);
    Write(stream.bytes, cells.NumCells);
    Write(stream.bytes, cells.CellsVisible);
    Write(stream.bytes, cells.CellsRevealed);
    return stream;
}

// Linux XP2 RVA 0x21a7900
IStream& operator>>(IStream& stream, ai::ExplorationInfo& cells) {
    version(stream.bytes, 1);
    Read(stream.bytes, cells.NumCells);
    Read(stream.bytes, cells.CellsVisible);
    Read(stream.bytes, cells.CellsRevealed);
    return stream;
}

// Linux XP2 RVA 0x21a7950
OStream& operator<<(OStream& stream, const ai::TargetList& list) {
    Write(stream.bytes, 1);
    Write(stream.bytes, list.size());
    for (const auto& target : list) stream << target;
    return stream;
}

// Linux XP2 RVA 0x21a7990
IStream& operator>>(IStream& stream, ai::TargetList& list) {
    version(stream.bytes, 1);
    list.clear();
    unsigned count;
    Read(stream.bytes, count);
    // Append before extracting fields. Grow on demand for untrusted counts.
    for (unsigned i = 0; i < count; ++i) {
        ai::AiTarget target;
        list.push_back(target);
        stream >> list.begin()[i];
    }
    return stream;
}

// Linux XP2 RVA 0x21a79c0
OStream& operator<<(OStream& stream, const ai::Targets& targets) {
    auto& out = stream.bytes;
    const auto& types = targetTypes();
    if (!targets.m_player || !targets.m_Initialized ||
        (targets.targetTypes && targets.targetTypes != &types) ||
        targets.m_desiredTargets.get().size() != types.GetCount())
        throw std::invalid_argument("unbound target owner or catalog");
    Write(out, 4);
    Simulation::Initialization::WritePlayerID(out, targets.m_player->GetID());
    WriteIndexHashArray(out, targets.m_desiredTargets.get().data(), types);
    Write(out, targets.newWarStarted());
    stream << targets.GetKnowledgeBase();
    Write(out, std::uint32_t(targets.GetOperationStartPoints().size()));
    for (const auto& point : targets.GetOperationStartPoints()) Write(out, point);
    Write(out, targets.GetReleaseTurn());
    writeVisibility(stream, targets.m_mapAreaVisibility);
    writeVisibility(stream, targets.m_mapVisibility);
    return stream << targets.GetTargetList();
}

// Linux XP2 RVA 0x21a7a80
IStream& operator>>(IStream& stream, ai::Targets& targets) {
    auto& in = stream.bytes;
    version(in, 4);
    int owner;
    Read(in, owner);
    if (unsigned(owner) >= 64) throw std::invalid_argument("invalid target owner");
    auto& player = GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes(owner));
    const auto& types = targetTypes();
    if ((targets.targetTypes && targets.targetTypes != &types) || player.EditTargets() != &targets)
        throw std::invalid_argument("target owner or catalog differs from host");
    if (!targets.sites_ || !targets.strength_ || !player.game || !player.player_signals ||
        &targets.sites_->terrain.builder.game.grants.game != player.game ||
        &targets.strength_->units != &targets.sites_->terrain.builder.game.grants)
        throw std::invalid_argument("missing target services");
    targets.bindOwner(player, player.GetLevel(player.game->config) == Simulation::Initialization::barbarian);
    auto& knowledge = targets.forLoad(targets.m_knowledgeBase);
    knowledge.game = player.game;
    knowledge.relations = targets.relations;
    targets.m_desiredTargets.Reset();
    ReadIndexHashArray(in, targets.m_desiredTargets.edit().data(), types);
    Read(in, targets.forLoad(targets.m_newWarStarted));
    stream >> knowledge;
    if (int(knowledge.m_owner) != owner)
        throw std::invalid_argument("target knowledge belongs to another player");
    auto& points = targets.forLoad(targets.m_operationStartPoints);
    points.clear();
    unsigned count;
    Read(in, count);
    for (unsigned i = 0; i < count; ++i)
        Read(in, points.emplace_back());
    Read(in, targets.forLoad(targets.m_releaseTurn));
    readVisibility(stream, targets.m_mapAreaVisibility);
    readVisibility(stream, targets.m_mapVisibility);
    stream >> targets.editTargets();
    targets.InitializeSignals();
    targets.InitArchive();
    targets.m_Initialized = true;
    return stream;
}

} // namespace Serialization
