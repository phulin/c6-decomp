#pragma once
#include "GameCore/AI/Control/Manager.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/FreeCities/Manager.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Manager.hpp"
inline bool GameCore::AI::Control::Manager::IsInitialized() const { return m_bInitialized.get(); }
inline bool GameCore::AI::Control::Manager::HasOutOfTurnProcessing() const { return m_hasOutOfTurnProcessing.get(); }
#include "GameCore/Player/Instance.inl"
#include "GameCore/AI/Control/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Formation/Instance.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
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
