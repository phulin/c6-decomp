#include "Serialization/MilitaryStream.hpp"

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/AiOperationType.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "Serialization/Array.hpp"
#include "Serialization/ArrayStream.hpp"
#include "Serialization/PlayerID.hpp"
#include "Serialization/RecycledStream.hpp"
#include "Serialization/StringStream.hpp"

#include <algorithm>
#include <bit>

namespace Serialization {
using Simulation::MessageStream::Read;
using Simulation::MessageStream::Write;
namespace {
using GameCore::AI::Military;
using GameCore::AI::MilitaryDefense;
using namespace GameCore::AI::Operation;
using namespace GameCore::Definitions;
using GameCore::Context::Globals;
using Simulation::RecycledStream::word;

void checkVersion(std::istream& in, unsigned version) {
    if (word(in) != version) throw std::invalid_argument("unsupported XP2 military record");
}

template<class Vector, class Writer>
void writeList(std::ostream& out, const Vector& values, Writer write) {
    if (values.size() > UINT32_MAX) throw std::length_error("oversized military list");
    Write(out, unsigned(values.size()));
    for (const auto& value : values) write(value);
}

template<class Vector, class Reader>
void readList(std::istream& in, Vector& values, Reader read) {
    const auto count = word(in);
    values.clear();
    for (unsigned i = 0; i < count; ++i) read(values.emplace_back());
}

void writeIds(std::ostream& out, const GameCore::IdList& ids) {
    Simulation::MessageStream::WriteArray(out, std::span<const unsigned>{ids});
}

void readIds(std::istream& in, GameCore::IdList& ids) {
    readList(in, ids, [&](auto& id) { Read(in, id); });
}
} // namespace

// Linux XP2 RVA 0x215bc20
OStream& operator<<(OStream& stream, const TeamRequirement& r) {
    auto& out = stream.bytes;
    Write(out, 2u);
    Write(out, r.UnitTagHash);
    Write(out, r.UnitRequirementHash);
    Write(out, r.MinUnits);
    Write(out, r.MaxUnits);
    Write(out, std::bit_cast<unsigned>(r.MinPercentage));
    Write(out, std::bit_cast<unsigned>(r.MaxPercentage));
    Write(out, r.ReconsiderUntilReady);
    return stream;
}

// Linux XP2 RVA 0x215bca0
IStream& operator>>(IStream& stream, TeamRequirement& r) {
    auto& in = stream.bytes;
    checkVersion(in, 2);
    Read(in, r.UnitTagHash);
    Read(in, r.UnitRequirementHash);
    Read(in, r.MinUnits);
    Read(in, r.MaxUnits);
    r.MinPercentage = std::bit_cast<float>(word(in));
    r.MaxPercentage = std::bit_cast<float>(word(in));
    Read(in, r.ReconsiderUntilReady);
    return stream;
}

// Linux XP2 RVA 0x215bd40
OStream& operator<<(OStream& stream, const TeamDefinition& d) {
    auto& out = stream.bytes;
    Write(out, 2u);
    Write(out, d.MinUnits);
    Write(out, d.MaxUnits);
    Write(out, std::bit_cast<unsigned>(d.StrengthAdvantage));
    Write(out, std::bit_cast<unsigned>(d.OngoingStrengthAdvantage));
    Write(out, d.SafeRallyPoint);
    Write(out, d.ConditionHash);
    writeList(out, d.Requirements, [&](const auto& row) { stream << row; });
    return stream;
}

// Linux XP2 RVA 0x215bdc0
IStream& operator>>(IStream& stream, TeamDefinition& d) {
    auto& in = stream.bytes;
    checkVersion(in, 2);
    Read(in, d.MinUnits);
    Read(in, d.MaxUnits);
    d.StrengthAdvantage = std::bit_cast<float>(word(in));
    d.OngoingStrengthAdvantage = std::bit_cast<float>(word(in));
    Read(in, d.SafeRallyPoint);
    Read(in, d.ConditionHash);
    readList(in, d.Requirements, [&](auto& row) { stream >> row; });
    return stream;
}

// Linux XP2 RVA 0x215be50
OStream& operator<<(OStream& stream, const OperationDef& d) {
    using Simulation::MessageStream::WriteString;
    auto& out = stream.bytes;
    Write(out, 7u);
    WriteString(out, d.OpName);
    Write(out, d.NameHash);
    Write(out, d.TargetType);
    Write(out, d.TargetParameter);
    Write(out, d.UpdateTeamPoints);
    Write(out, d.OpType);
    WriteString(out, d.BehaviorTreeName);
    Write(out, d.Priority);
    writeList(out, d.Teams, [&](const auto& team) { stream << team; });
    Write(out, d.MaxDistInRegion);
    Write(out, d.MaxDistInArea);
    Write(out, d.MaxDistInWorld);
    Write(out, d.MaxTargetStrength);
    Write(out, d.MaxTargetDefense);
    Write(out, std::bit_cast<unsigned>(d.MinOddsOfSuccess));
    Write(out, d.SelfStart);
    Write(out, d.MustBeAtWar);
    Write(out, d.MustHaveNukes);
    Write(out, d.MustHaveMinUnits);
    WriteString(out, d.EnemyType);
    WriteString(out, d.TargetLuaScript);
    WriteString(out, d.ActiveEmergency);
    return stream;
}

// Linux XP2 RVA 0x215bf90
IStream& operator>>(IStream& stream, OperationDef& d) {
    using Simulation::MessageStream::ReadString;
    auto& in = stream.bytes;
    checkVersion(in, 7);
    ReadString(in, d.OpName);
    Read(in, d.NameHash);
    Read(in, d.TargetType);
    Read(in, d.TargetParameter);
    Read(in, d.UpdateTeamPoints);
    Read(in, d.OpType);
    ReadString(in, d.BehaviorTreeName);
    Read(in, d.Priority);
    readList(in, d.Teams, [&](auto& team) { stream >> team; });
    Read(in, d.MaxDistInRegion);
    Read(in, d.MaxDistInArea);
    Read(in, d.MaxDistInWorld);
    Read(in, d.MaxTargetStrength);
    Read(in, d.MaxTargetDefense);
    d.MinOddsOfSuccess = std::bit_cast<float>(word(in));
    Read(in, d.SelfStart);
    Read(in, d.MustBeAtWar);
    Read(in, d.MustHaveNukes);
    Read(in, d.MustHaveMinUnits);
    ReadString(in, d.EnemyType);
    ReadString(in, d.TargetLuaScript);
    ReadString(in, d.ActiveEmergency);
    return stream;
}

// Linux XP2 RVA 0x215c180
OStream& operator<<(OStream& stream, const OperationTarget& t) {
    auto& out = stream.bytes;
    Write(out, 1u);
    Simulation::Initialization::WritePlayerID(out, int(t.Enemy));
    Write(out, t.TargetType);
    Write(out, t.Location);
    Write(out, t.Rally);
    Write(out, t.TargetId);
    return stream;
}

// Linux XP2 RVA 0x215c1f0
IStream& operator>>(IStream& stream, OperationTarget& t) {
    auto& in = stream.bytes;
    checkVersion(in, 1);
    int enemy;
    Simulation::Initialization::ReadPlayerID(in, enemy);
    t.Enemy = GameCore::PlayerTypes{enemy};
    Read(in, t.TargetType);
    Read(in, t.Location);
    Read(in, t.Rally);
    Read(in, t.TargetId);
    return stream;
}

// Linux XP2 RVA 0x215c250
OStream& operator<<(OStream& stream, const OperationTeam& t) {
    auto& out = stream.bytes;
    Write(out, 3u);
    Write(out, t.m_isAtMinimums);
    Write(out, t.m_isReady);
    Write(out, t.m_isFullStrength);
    WriteIndexToHash(out, unsigned(t.m_neededUnit), GetUnitDefinitions());
    writeIds(out, t.m_teamMembers);
    writeIds(out, t.m_newTeamMembers);
    writeList(out, t.m_memberStorage, [&](const auto& ids) { writeIds(out, ids); });
    writeList(out, t.m_memberStorageLocation, [&](const auto& point) { Write(out, point); });
    writeIds(out, t.m_endangeredMembers);
    Write(out, t.m_hasEnemiesNear);
    writeList(out, t.m_opPositions, [&](const auto& point) { Write(out, point); });
    Write(out, t.m_localEnemyStrength);
    Write(out, t.m_localTeamStrength);
    return stream;
}

// Linux XP2 RVA 0x215c340
IStream& operator>>(IStream& stream, OperationTeam& t) {
    auto& in = stream.bytes;
    checkVersion(in, 3);
    Read(in, t.m_isAtMinimums);
    Read(in, t.m_isReady);
    Read(in, t.m_isFullStrength);
    t.m_neededUnit = GameCore::UnitTypes(ReadHashToIndex(in, GetUnitDefinitions()));
    readIds(in, t.m_teamMembers);
    readIds(in, t.m_newTeamMembers);
    readList(in, t.m_memberStorage, [&](auto& ids) { readIds(in, ids); });
    readList(in, t.m_memberStorageLocation, [&](auto& point) { Read(in, point); });
    readIds(in, t.m_endangeredMembers);
    Read(in, t.m_hasEnemiesNear);
    ReadArrayVersioned(in, t.m_opPositions.data(), t.m_opPositions.size(), 3, 3, GameCore::PlotCoord{},
                       [](auto& input, auto& point) { Read(input, point); });
    Read(in, t.m_localEnemyStrength);
    Read(in, t.m_localTeamStrength);
    return stream;
}

// Linux XP2 RVA 0x215c490
OStream& operator<<(OStream& stream, const Operation& op) {
    auto& out = stream.bytes;
    Write(out, 6u);
    Write(out, op.GetOwner() ? op.GetOwner()->GetID() : -1);
    stream << op.GetOpDef();
    writeList(out, op.teams(), [&](const auto& team) { stream << team; });
    stream << op.target();
    Write(out, op.rallyPoint());
    Write(out, op.blockedTurns());
    Write(out, op.GetTreeControlId());
    Write(out, op.GetTreeManagerId());
    stream << op.backupTarget();
    Write(out, op.forceTargetSwitch());
    Write(out, op.GetCombatStrength());
    Write(out, op.GetTargetStrength());
    Write(out, op.currentCombatStrength());
    Write(out, op.forceReady());
    Write(out, op.IsWarReady());
    Write(out, op.IsEmergencyOperation());
    Write(out, op.GetControlId());
    return stream;
}

// Linux XP2 RVA 0x215c5d0
IStream& operator>>(IStream& stream, Operation& op) {
    auto& in = stream.bytes;
    checkVersion(in, 6);
    int owner;
    Read(in, owner);
    auto& def = op.editOpDefinition();
    stream >> def;
    auto& teams = op.editTeams();
    teams.clear();
    const auto count = word(in);
    if (owner >= 0 && count > def.Teams.size()) throw std::invalid_argument("missing operation team definition");
    for (unsigned i = 0; i < count; ++i) stream >> teams.emplace_back();
    stream >> op.editTarget();
    Read(in, op.editRallyPoint());
    Read(in, op.editBlockedTurns());
    Read(in, op.editTreeControlId());
    // Delay publishing this ID until destruction can safely reach the owning tree manager.
    const auto treeId = word(in);
    stream >> op.editBackupTarget();
    Read(in, op.editForceTargetSwitch());
    Read(in, op.editOpStrength());
    Read(in, op.editTargetStrength());
    Read(in, op.editCurrentCombatStrength());
    Read(in, op.editForceReady());
    bool war, emergency;
    Read(in, war);
    op.SetWarReady(war);
    Read(in, emergency);
    op.SetIsEmergency(emergency);
    Read(in, op.editControlId());
    auto* player = owner < 0 ? nullptr : &Globals::GetPlayer(GameCore::PlayerTypes{owner});
    if (treeId != UINT32_MAX && (!player || !player->behavior_trees))
        throw std::invalid_argument("operation requires a tree manager");
    op.m_player = player;
    op.editTreeManagerId() = treeId;
    if (player) {
        for (unsigned i = 0; i < count; ++i) teams[i].Initialize(player, def.Teams[i]);
        if (treeId != UINT32_MAX)
            if (auto* tree = player->GetBehaviorTreeManager().FindById(treeId)) tree->AssignOperation(&op);
    }
    op.InitArchive();
    return stream;
}

// Linux XP2 RVA 0x2145270
OStream& operator<<(OStream& stream, const MilitaryDefense::Assignment& a) {
    Write(stream.bytes, 1u);
    Write(stream.bytes, a.AssignedUnit);
    Write(stream.bytes, a.Location);
    return stream;
}

// Linux XP2 RVA 0x21452b0
IStream& operator>>(IStream& stream, MilitaryDefense::Assignment& a) {
    checkVersion(stream.bytes, 1);
    Read(stream.bytes, a.AssignedUnit);
    Read(stream.bytes, a.Location);
    return stream;
}

// Linux XP2 RVA 0x21452f0
OStream& operator<<(OStream& stream, const MilitaryDefense& d) {
    auto& out = stream.bytes;
    Write(out, 1u);
    Write(out, d.m_player->GetID());
    Write(out, d.m_type);
    Write(out, d.m_subject);
    Write(out, d.m_desiredNumUnits);
    Write(out, d.m_currentNumUnits);
    writeList(out, d.m_assignments, [&](const auto& value) { stream << value; });
    return stream;
}

// Linux XP2 RVA 0x2145370
IStream& operator>>(IStream& stream, MilitaryDefense& d) {
    auto& in = stream.bytes;
    checkVersion(in, 1);
    GameCore::PlayerTypes owner;
    Read(in, owner);
    d.m_player = &Globals::GetPlayer(owner);
    Read(in, d.m_type);
    Read(in, d.m_subject);
    Read(in, d.m_desiredNumUnits);
    Read(in, d.m_currentNumUnits);
    readList(in, d.m_assignments, [&](auto& value) { stream >> value; });
    return stream;
}

using GameCore::AI::ActiveOperations;

// Linux XP2 RVA 0x214d840
OStream& operator<<(OStream& stream, const ActiveOperations& slots) {
    auto& out = stream.bytes;
    Write(out, 0x10001u);
    Write(out, 16u);
    Write(out, slots.Capacity());
    Write(out, slots.size());
    for (const auto& op : slots) {
        if (slots.Find(op.GetControlId()) != &op) throw std::invalid_argument("operation ID differs from slot");
        Write(out, int(slots.Slot(op.GetControlId())));
        stream << op;
    }
    Write(out, slots.Generation());
    const auto free = slots.FreeIndices();
    Write(out, unsigned(free.size()));
    Write(out, slots.FirstFree());
    Write(out, free.empty() ? UINT32_MAX : free.back());
    for (auto index : free) Write(out, index);
    return stream;
}

// Linux XP2 RVA 0x2150570
IStream& operator>>(IStream& stream, ActiveOperations& slots) {
    auto& in = stream.bytes;
    checkVersion(in, 0x10001);
    if (word(in) != 16) throw std::invalid_argument("invalid operation slot width");
    const auto capacity = word(in);
    if (capacity > slots.limit || capacity % 8) throw std::invalid_argument("invalid operation capacity");
    if (capacity != slots.Capacity()) {
        slots.Destroy();
        slots.Reserve(capacity);
    }
    const auto count = word(in);
    if (count > capacity) throw std::invalid_argument("invalid operation count");
    std::vector<bool> used(capacity);
    for (unsigned i = 0; i < count; ++i) {
        const auto slot = word(in);
        if (slot >= capacity || used[slot]) throw std::invalid_argument("invalid operation slot");
        used[slot] = true;
        auto& op = *slots.AddAt(slot);
        stream >> op;
        if (op.GetControlId() == UINT32_MAX || slots.Slot(op.GetControlId()) != slot)
            throw std::invalid_argument("operation ID differs from slot");
    }
    slots.Generation() = Simulation::RecycledStream::generation(in);
    slots.RestoreFreeIndices(Simulation::RecycledStream::links(in, used, count, slots.size()));
    return stream;
}

// Linux XP2 RVA 0x21453f0
OStream& operator<<(OStream& stream, const Military& m) {
    auto& out = stream.bytes;
    if (!m.m_player || m.m_regionalMilitaryStrength.size() != 64)
        throw std::invalid_argument("uninitialized military");
    Write(out, 14u);
    Simulation::Initialization::WritePlayerID(out, m.m_player->GetID());
    Write(out, m.m_regionalCombatStrength);
    Write(out, m.m_regionalEnemyStrength);
    Write(out, m.m_regionalOtherStrength);
    Write(out, m.m_onWarFooting);
    writeList(out, m.m_turnsCitiesTaken, [&](int turn) { Write(out, turn); });
    Write(out, m.m_desiredNumExplorers);
    Write(out, m.m_desiredNumNavalExplorers);
    Write(out, m.m_currentExplorers);
    Write(out, m.m_currentNavalExplorers);
    Write(out, m.m_allowUnitConstruction);
    WriteIndexToHash(out, unsigned(m.m_mostDesiredTech), GetTechnologyDefinitions());
    writeList(out, m.m_prepareForWarWith, [&](bool war) { Write(out, war); });
    writeList(out, m.m_playerRivals, [&](bool rival) { Write(out, rival); });
    auto indexed = [&](const auto& values, const auto& definitions) {
        if (values.size() != definitions.GetCount()) throw std::invalid_argument("military definition count");
        WriteIndexHashArray(out, values.data(), definitions);
    };
    if (!m.m_allowedOperationTypes.empty()) {
        indexed(m.m_allowedOperationTypes, GetAiOperationTypeDefinitions());
        indexed(m.m_perWarOperationTypes, GetAiOperationTypeDefinitions());
        indexed(m.m_currentOperationTypes, GetAiOperationTypeDefinitions());
    }
    stream << m.m_activeOperations;
    Simulation::MessageStream::WriteArray(out, std::span<const int>{m.m_regionalMilitaryStrength.data(), 64});
    indexed(m.m_modifiedUnitPreferences, GetUnitPromotionClassDefinitions());
    indexed(m.m_pseudoYieldPreferences, GetPseudoYieldDefinitions());
    writeList(out, m.m_civDefense, [&](const auto& defense) { stream << defense; });
    writeList(out, m.m_levyMilitaryCost, [&](const auto& value) { Write(out, value); });
    writeList(out, m.m_levyMilitaryValue, [&](const auto& value) { Write(out, value); });
    return stream;
}

// Linux XP2 RVA 0x2145620
IStream& operator>>(IStream& stream, Military& m) {
    auto& in = stream.bytes;
    checkVersion(in, 14);
    int id;
    Read(in, id);
    auto& player = Globals::GetPlayer(GameCore::PlayerTypes{id});
    if (!player.game || !Globals::GetGame() || !Globals::GetGame()->HasGlobalAi() ||
        !Globals::GetContext() || !Globals::GetDefinitions() || !player.ai_control || !player.behavior_trees)
        throw std::invalid_argument("missing military load context");
    m.bind(player);
    m.m_opEvaluators.clear();
    m.InitializeLists(&player);
    Read(in, m.m_regionalCombatStrength);
    Read(in, m.m_regionalEnemyStrength);
    Read(in, m.m_regionalOtherStrength);
    Read(in, m.m_onWarFooting);
    readList(in, m.m_turnsCitiesTaken, [&](auto& turn) { Read(in, turn); });
    Read(in, m.m_desiredNumExplorers);
    Read(in, m.m_desiredNumNavalExplorers);
    Read(in, m.m_currentExplorers);
    Read(in, m.m_currentNavalExplorers);
    Read(in, m.m_allowUnitConstruction);
    m.m_syncArchive.variables[24].dirty = true;
    m.m_mostDesiredTech = GameCore::TechTypes(ReadHashToIndex(in, GetTechnologyDefinitions()));
    readList(in, m.m_prepareForWarWith, [&](bool& war) { Read(in, war); });
    readList(in, m.m_playerRivals, [&](bool& rival) { Read(in, rival); });
    if (!m.m_allowedOperationTypes.empty()) {
        // XP2 keeps both leader queries and consumes the two saved limits into scratch.
        const auto& definitions = GetAiOperationTypeDefinitions();
        Military::Limits scratch;
        scratch.assign(definitions.GetCount(), 0);
        ReadIndexHashArray(in, scratch.data(), definitions);
        ReadIndexHashArray(in, scratch.data(), definitions);
        if (m.m_currentOperationTypes.size() != definitions.GetCount())
            throw std::invalid_argument("military operation definition count");
        ReadIndexHashArray(in, m.m_currentOperationTypes.data(), definitions);
    }
    // Control was already restored. Replacing old slots must not retire its trees.
    for (auto& op : m.m_activeOperations) op.editTreeManagerId() = UINT32_MAX;
    m.m_activeOperations.Clear();
    stream >> m.m_activeOperations;
    for (const auto& op : m.m_activeOperations)
        if (op.GetOwner() != &player) throw std::invalid_argument("foreign military operation");
    m.m_syncArchive.variables[9].dirty = true;
    m.m_regionalMilitaryStrength.assign(64, 0);
    Simulation::MessageStream::ReadArray(in, std::span<int>{m.m_regionalMilitaryStrength.data(), 64});
    // Both calls use PseudoYield, including the saved promotion-class hashes at 0x21459db.
    const auto& yields = GetPseudoYieldDefinitions();
    std::vector<GameCore::FixedPoint> modified(yields.GetCount());
    ReadIndexHashArray(in, modified.data(), yields);
    std::copy_n(modified.begin(), std::min(modified.size(), m.m_modifiedUnitPreferences.size()),
                m.m_modifiedUnitPreferences.begin());
    if (m.m_pseudoYieldPreferences.size() != yields.GetCount())
        throw std::invalid_argument("military pseudo-yield definition count");
    ReadIndexHashArray(in, m.m_pseudoYieldPreferences.data(), yields);
    readList(in, m.m_civDefense, [&](auto& defense) { stream >> defense; });
    readList(in, m.m_levyMilitaryCost, [&](auto& value) { Read(in, value); });
    readList(in, m.m_levyMilitaryValue, [&](auto& value) { Read(in, value); });
    m.InitArchive();
    return stream;
}

} // namespace Serialization
