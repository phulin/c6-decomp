#pragma once
#include "GameCore/Messages/GameUpdate.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "GameCore/ActionTypes.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Processor.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "Platform/Memory.hpp"
#include "Platform/Logging.hpp"
#include "Platform/String.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Exports/Calendar.hpp"
#include "GameCore/Exports/Definitions.hpp"
#include "GameCore/Exports/DiplomacyManager.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Messages/CivicsCommand.hpp"
#include "GameCore/Messages/DiplomacyAction.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Messages/DiplomacySession.hpp"
#include "GameCore/Messages/DiplomacyStatement.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Allocator.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
namespace GameCore::Messages {
inline void GameUpdate::Init(GameCore::PlayerTypes eFrom,
                      bool bInitialTurnProcessing, uint uiPasses) {
    m_eFrom = eFrom;
    m_uiPasses = uiPasses > 1 ? uiPasses : 1;
    m_bInitialTurnProcessing = bInitialTurnProcessing;
}
}
namespace GameCore::Messages {
inline const char * GameUpdate::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* GameUpdate::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_GameUpdate.h",
                27, 51, 0) GameUpdate();
}
}
