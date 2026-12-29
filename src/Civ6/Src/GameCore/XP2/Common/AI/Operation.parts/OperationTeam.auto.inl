#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
inline bool GameCore::AI::Operation::OperationTeam::MeetsMinimumRequirements() const {
    return m_isAtMinimums;
}
inline bool GameCore::AI::Operation::OperationTeam::HasEnemiesInArea() const {
    return m_hasEnemiesNear;
}
namespace GameCore::AI::Operation {
inline void OperationTeam::Initialize(GameCore::Player::Instance * player, const GameCore::AI::Operation::TeamDefinition & def) {
    m_player = player;
    m_teamDef = &def;
}
}
namespace GameCore::AI::Operation {
inline GameCore::UnitTypes OperationTeam::GetNeededUnit() const {
    return m_neededUnit;
}
}
namespace GameCore::AI::Operation {
inline bool OperationTeam::IsFullStrengfth(const GameCore::Player::Instance *, bool) const {
    return m_isFullStrength;
}
}
namespace GameCore::AI::Operation {
inline void OperationTeam::AddEndangeredUnit(GameCore::IDType unitId) {
    m_endangeredMembers.push_back(unitId);
}
}
namespace GameCore::AI::Operation {
inline uint OperationTeam::size() const {
    return static_cast<unsigned>(m_teamMembers.size());
}
}
namespace GameCore::AI::Operation {
inline const GameCore::IdList & OperationTeam::GetEndangeredMembers() const {
    return m_endangeredMembers;
}
}
namespace GameCore::AI::Operation {
inline bool OperationTeam::HasUnitList(uint list) const {
    return list < m_memberStorage.size();
}
}
namespace GameCore::AI::Operation {
inline void OperationTeam::SetRallyPoint(const GameCore::PlotCoord & rally) {
    m_opPositions[OP_RALLY_POSITION] = rally;
}
}
namespace GameCore::AI::Operation {
inline void OperationTeam::SetTargetPoint(const GameCore::PlotCoord & target) {
    m_opPositions[OP_TARGET_POSITION] = target;
}
}
namespace GameCore::AI::Operation {
inline bool OperationTeam::HasUnitListLocation(uint list) const {
    return list < m_memberStorageLocation.size();
}
}
namespace GameCore::AI::Operation {
inline bool OperationTeam::HasUnit(const GameCore::Unit::Instance * unit) const {
    return std::find(m_teamMembers.begin(), m_teamMembers.end(), unit->GetID()) != m_teamMembers.end();
}
}
namespace GameCore::AI::Operation {
inline OperationTeam::iterator OperationTeam::begin() {
    return m_teamMembers.begin();
}
}
namespace GameCore::AI::Operation {
inline OperationTeam::iterator OperationTeam::end() {
    return m_teamMembers.end();
}
}
namespace GameCore::AI::Operation {
inline void OperationTeam::RemoveUnit(GameCore::IDType unitId) {
    m_teamMembers.erase(std::remove(m_teamMembers.begin(), m_teamMembers.end(), unitId), m_teamMembers.end());
}
}
namespace GameCore::AI::Operation {
inline bool OperationTeam::DoesUnitNeedFormation(GameCore::IDType unit, GameCore::IDType & partner, GameCore::PlotCoord & location) const {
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
}
namespace GameCore::AI::Operation {
inline const GameCore::PlotCoord & OperationTeam::GetUnitListLocation(uint list) const {
    return m_memberStorageLocation[list < m_memberStorageLocation.size() ? list : 0];
}
}
