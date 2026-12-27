#pragma once
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Context/Instance.inl"
#include "GameCore/Cache/Context/Instance.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Tutorial/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/YieldMonitor/Instance.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/WorldBuilder/Manager.inl"
inline GameCore::Configuration::Game::Instance & GameCore::Context::Instance::EditConfiguration() { return m_kConfiguration; }
inline GameCore::Game::Instance * GameCore::Context::Instance::GetGame() { return m_pkGame; }
inline GameCore::Tutorial::Instance * GameCore::Context::Instance::GetTutorial() { return m_pkTutorial; }
inline bool GameCore::Context::Instance::IsLoading() const { return m_bIsLoading; }
namespace GameCore::Context {
inline const GameCore::Game::Instance* Instance::GetGame() const {
    return m_pkGame;
}
}
namespace GameCore::Context {
inline GameCore::Scripting::Manager& Instance::GetScripting() {
    return *m_pkScriptingManager;
}
}
