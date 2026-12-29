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

inline bool GameCore::AI::Planning::Instance::HasPotentialKill() const {
    return m_hasKill;
}
inline bool GameCore::AI::Planning::Instance::GetsCombatInfo() const {
    return true;
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

namespace GameCore::AI::Planning {
inline Instance::~Instance() {
    m_availablePlots.clear();
}
}

namespace GameCore::AI::Planning {
inline const GameCore::Unit::Instance * Instance::GetUnit() const { return m_unit; }
}
