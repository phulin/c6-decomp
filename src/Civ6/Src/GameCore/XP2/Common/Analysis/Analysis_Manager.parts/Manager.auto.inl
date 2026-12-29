#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Telemetry/src/Telemetry.parts/TagData.inl"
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
