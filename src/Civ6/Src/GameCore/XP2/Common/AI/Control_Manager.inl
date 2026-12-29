#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
inline bool GameCore::AI::Control::Manager::IsInitialized() const { return m_bInitialized.get(); }
inline bool GameCore::AI::Control::Manager::HasOutOfTurnProcessing() const { return m_hasOutOfTurnProcessing.get(); }
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
namespace GameCore::AI::Control {
inline GameCore::PlayerTypes Manager::GetPlayer() const {
    return m_player->GetID();
}
}
namespace GameCore::AI::Control {
inline void Manager::DestroyController(GameCore::AI::Control::Instance * controller) {
    GameCore::IDType controlId = controller->GetID();
    if (m_destroying != controlId) {
        FreeUnits(controlId);
        m_controllers.Remove(controlId);
    }
}
}
