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

} // namespace GameCore::AI::Operation
