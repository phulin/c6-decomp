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
