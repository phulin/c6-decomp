#pragma once
#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Analysis/Manager.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GameSpeed.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "FixedPointT.inl"
#include "Platform/Functions.hpp"
#include "String/Basic.hpp"
#include "Telemetry/TagData.inl"
namespace GameCore::Analysis {
inline void Manager::UnsubscribeFromSignals() {
    if (auto* game = Context::Globals::EditGame())
        game->GetSignals().OnPlayerTurnStarted.Unsubscribe(m_onPlayerTurnStarted);
}
}
namespace GameCore::Analysis {
inline const GameCore::Analysis::Technology & Manager::GetTechnology() const { return m_Technology; }
}
namespace GameCore::Analysis {
inline const GameCore::Analysis::Civic & Manager::GetCivic() const { return m_Civic; }
}
