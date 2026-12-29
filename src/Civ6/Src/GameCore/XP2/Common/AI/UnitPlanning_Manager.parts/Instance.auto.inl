#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
namespace GameCore::AI::Planning {
inline Instance::const_iterator Instance::begin() const {
    return m_availablePlots.begin();
}
}
namespace GameCore::AI::Planning {
inline Instance::const_iterator Instance::end() const {
    return m_availablePlots.end();
}
}
namespace GameCore::AI::Planning {
inline Instance::Instance() : m_unit(nullptr), m_kUnitLocation(), m_hasKill(false) {
}
}
namespace GameCore::AI::Planning {
inline void Instance::Initialize(GameCore::Unit::Instance * unit, const GameCore::AI::Targets & targets, int numTurns) {
    m_unit = unit;
    m_combatRange = unit->GetRange();
    m_hasKill = false;
    m_turnsToSearch = numTurns;
    const int radius = m_unit->GetMaxMoves() * numTurns;
    m_availablePlots.reserve(1 + 3 * radius * (radius + 1));
    SetupTargets(targets);
}
}
namespace GameCore::AI::Planning {
inline void Instance::Execute() {
    if (!m_unit || m_unit->IsDelayedDeath() || m_unit->GetDomain() == static_cast<GameCore::DomainTypes>(1)) return;
    UpdateCachedValues();
    if (m_unit->GetFormation())
        GameCore::Formation::Movement::BreadthFirstSearch(m_unit->GetFormation(), *this, true, m_turnsToSearch, 0x115);
}
}
inline bool GameCore::AI::Planning::Instance::HasPotentialKill() const {
    return m_hasKill;
}
inline bool GameCore::AI::Planning::Instance::GetsCombatInfo() const {
    return true;
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
namespace GameCore::AI::Planning {
inline AutoVariableString Instance::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("Unit %i:%i, %i plots, %i targets",
        m_unit->GetType(), m_unit->GetID(), m_availablePlots.size(), m_availableTargets.size());
    return text;
}
}
namespace GameCore::AI::Planning {
inline Instance::~Instance() {
    m_availablePlots.clear();
}
}
namespace GameCore::AI::Planning {
inline void Instance::Reinitialize(const GameCore::AI::Targets & targets, int) {
    // XP2 retains the original search horizon and allocation.
    m_availablePlots.clear();
    SetupTargets(targets);
}
}
namespace GameCore::AI::Planning {
inline const GameCore::Unit::Instance * Instance::GetUnit() const { return m_unit; }
}
namespace GameCore::AI::Planning {
inline bool Instance::IsUnit(GameCore::IDType id) const {
    return m_unit->GetID() == id;
}
}
