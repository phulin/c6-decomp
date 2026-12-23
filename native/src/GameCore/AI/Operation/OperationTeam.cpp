#include "GameCore/AI/AiTarget.hpp"
#include "GameCore/Player/Units.hpp"
#include "Types/Vector.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "Hex/Functions.hpp"
#include "GameCore/AI/Operation/OperationTeam.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Operation/TeamDefinition.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAiInfo.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/MapAnalysis.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "RecycledIDContainer.hpp"

// Linux XP2 RVA 0x2167510
bool GameCore::AI::Operation::OperationTeam::MeetsMinimumRequirements() const {
    return m_isAtMinimums;
}

// Linux XP2 RVA 0x26f4a60
bool GameCore::AI::Operation::OperationTeam::HasEnemiesInArea() const {
    return m_hasEnemiesNear;
}

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x215c8b0
void OperationTeam::Initialize(GameCore::Player::Instance * player, const GameCore::AI::Operation::TeamDefinition & def) {
    m_player = player;
    m_teamDef = &def;
}

// Linux XP2 RVA 0x215d610
GameCore::UnitTypes OperationTeam::GetNeededUnit() const {
    return m_neededUnit;
}

// Linux XP2 RVA 0x215e410
bool OperationTeam::IsFullStrengfth(const GameCore::Player::Instance *, bool) const {
    return m_isFullStrength;
}

// Linux XP2 RVA 0x2161360
GameCore::IdList & OperationTeam::GetUnitList(uint list) {
    return m_memberStorage[list < m_memberStorage.size() ? list : 0];
}

// Linux XP2 RVA 0x2161390
const GameCore::IdList & OperationTeam::GetUnitList(uint list) const {
    return m_memberStorage[list < m_memberStorage.size() ? list : 0];
}

// Linux XP2 RVA 0x26d8160
void OperationTeam::AddEndangeredUnit(GameCore::IDType unitId) {
    m_endangeredMembers.push_back(unitId);
}

// Linux XP2 RVA 0x26f4a70
const GameCore::IdList & OperationTeam::GetNewUnits() const {
    return m_newTeamMembers;
}

// Linux XP2 RVA 0x26f4a80
uint OperationTeam::size() const {
    return static_cast<unsigned>(m_teamMembers.size());
}

// Linux XP2 RVA 0x26f4aa0
const GameCore::IdList & OperationTeam::GetEndangeredMembers() const {
    return m_endangeredMembers;
}

// Linux XP2 RVA 0x26f4ab0
int OperationTeam::GetStrengthAdvantage() const {
    return int(unsigned(m_localTeamStrength) - unsigned(m_localEnemyStrength));
}

// Linux XP2 RVA 0x2702c40
bool OperationTeam::HasUnitList(uint list) const {
    return list < m_memberStorage.size();
}

} // namespace GameCore::AI::Operation

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x215e2f0
OperationTeam::~OperationTeam() = default;

// Linux XP2 RVA 0x21674e0
void OperationTeam::SetRallyPoint(const GameCore::PlotCoord & rally) {
    m_opPositions[OP_RALLY_POSITION] = rally;
}

// Linux XP2 RVA 0x21674f0
void OperationTeam::SetTargetPoint(const GameCore::PlotCoord & target) {
    m_opPositions[OP_TARGET_POSITION] = target;
}

// Linux XP2 RVA 0x214f360
const GameCore::PlotCoord & OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS point) const {
    return m_opPositions[int(point)];
}

// Linux XP2 RVA 0x2702cb0
bool OperationTeam::HasUnitListLocation(uint list) const {
    return list < m_memberStorageLocation.size();
}

// Linux XP2 RVA 0x21613c0
GameCore::PlotCoord & OperationTeam::GetUnitListLocation(uint list) {
    return m_memberStorageLocation[list < m_memberStorageLocation.size() ? list : 0];
}

// Linux XP2 RVA 0x21613f0
const GameCore::PlotCoord & OperationTeam::GetUnitListLocation(uint list) const {
    return m_memberStorageLocation[list < m_memberStorageLocation.size() ? list : 0];
}

// Linux XP2 RVA 0x2160260
bool OperationTeam::HasUnit(const GameCore::Unit::Instance * unit) const {
    return std::find(m_teamMembers.begin(), m_teamMembers.end(), unit->GetID()) != m_teamMembers.end();
}

// Linux XP2 RVA 0x21601c0
void OperationTeam::AssignToTeam(GameCore::Unit::Instance * unit) {
    if (std::find(m_teamMembers.begin(), m_teamMembers.end(), unit->GetID()) != m_teamMembers.end())
        return;
    m_teamMembers.push_back(unit->GetID());
    m_newTeamMembers.push_back(unit->GetID());
}

// Linux XP2 RVA 0x215e180
OperationTeam::OperationTeam()
    : m_player(nullptr), m_teamDef(nullptr), m_isAtMinimums(false), m_isReady(false),
      m_isFullStrength(false), m_neededUnit(UnitTypes::NO_UNIT), m_hasEnemiesNear(false) {}

// Linux XP2 RVA 0x215e350
bool OperationTeam::IsReady(const GameCore::Player::Instance * player, bool isEmergency) const {
    if (!isEmergency || m_isReady) return m_isReady;
    const auto target = m_opPositions[OP_TARGET_POSITION];
    const auto& units = player->GetUnits();
    const auto& map = *Context::Globals::GetMap();
    for (auto id : m_teamMembers) {
        const auto* unit = units.Find(id);
        if (unit && map.GetPlotDistance(target, unit->GetLocation()) < 4) return true;
    }
    return m_isReady;
}

// Linux XP2 RVA 0x2161310
int OperationTeam::AddUnitList() {
    // Slot zero is the fallback for out-of-range requests.
    if (!m_memberStorage.size()) {
        m_memberStorage.push_back();
        m_memberStorageLocation.push_back();
    }
    m_memberStorage.push_back();
    m_memberStorageLocation.push_back();
    return int(m_memberStorage.size() - 1);
}

// Linux XP2 RVA 0x214f370
OperationTeam::const_iterator OperationTeam::begin() const {
    return m_teamMembers.begin();
}

// Linux XP2 RVA 0x214f380
OperationTeam::const_iterator OperationTeam::end() const {
    return m_teamMembers.end();
}

// Linux XP2 RVA 0x26d7660
OperationTeam::iterator OperationTeam::begin() {
    return m_teamMembers.begin();
}

// Linux XP2 RVA 0x26d7670
OperationTeam::iterator OperationTeam::end() {
    return m_teamMembers.end();
}

// Linux XP2 RVA 0x21602d0
void OperationTeam::RemoveUnit(GameCore::IDType unitId) {
    m_teamMembers.erase(std::remove(m_teamMembers.begin(), m_teamMembers.end(), unitId), m_teamMembers.end());
}

// Linux XP2 RVA 0x215dde0
bool OperationTeam::DoesUnitNeedFormation(GameCore::IDType unit, GameCore::IDType & partner, GameCore::PlotCoord & location) const {
    for (const FormationPairs & formation : m_formationPairs) {
        if (formation.FirstUnit == unit) {
            partner = formation.SecondUnit;
            location = formation.Location;
            return true;
        }
        if (formation.SecondUnit == unit) {
            partner = formation.FirstUnit;
            location = formation.Location;
            return true;
        }
    }
    return false;
}

} // namespace GameCore::AI::Operation
