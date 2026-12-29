#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_GamePaused.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.parts/BaseMessage.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Calendar.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Definitions.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_DiplomacyManager.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityCommand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CivicsCommand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyAction.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacySession.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyStatement.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "au/GameCore/Messages/GamePaused.cpp.h"

// Linux XP2 RVA 0x2d23220
bool GameCore::Messages::GamePaused::GetUnreadiesTurn() const {
    return false;
}

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d23100
GamePaused::GamePaused(bool gamePaused)
    : BaseMessage(HashValue, GetInstanceName()), m_gamePaused(gamePaused) {}

// Linux XP2 RVA 0x2d230d0
GamePaused::GamePaused()
    : BaseMessage(HashValue, GetInstanceName()), m_gamePaused(false) {}

const char* GamePaused::ms_szIntanceName = "GamePaused";

// Linux XP2 RVA 0x2d23140
void GamePaused::Execute() const {
    if (GameCore::Game::GetInstance().IsPaused() != m_gamePaused) {
        GameCore::Game::GetInstance().SetPaused(m_gamePaused);
    }
}

// Linux XP2 RVA 0x2d23170
void GamePaused::PutInBufferBody(Serialization::OStream& kStream) const {
    kStream << m_gamePaused;
}

// Linux XP2 RVA 0x2d23180
void GamePaused::SetFromBufferBody(Serialization::IStream& kStream) {
    kStream >> m_gamePaused;
}

} // namespace GameCore::Messages

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d23190
void GamePaused::DebugPrintBody(char* buffer, size_t size) const {
    Platform::snprintf(buffer, size, "gamePaused=%i", m_gamePaused);
}

} // namespace GameCore::Messages
