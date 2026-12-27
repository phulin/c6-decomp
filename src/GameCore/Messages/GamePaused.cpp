#include "Platform/String.hpp"
#include "GameCore/Messages/GamePaused.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Exports/Calendar.hpp"
#include "GameCore/Exports/Definitions.hpp"
#include "GameCore/Exports/DiplomacyManager.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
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

// Linux XP2 RVA 0x2d231b0
const char * GamePaused::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d231e0
BaseMessage* GamePaused::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_GamePaused.h",
                28, 51, 0) GamePaused();
}

} // namespace GameCore::Messages

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d23190
void GamePaused::DebugPrintBody(char* buffer, size_t size) const {
    Platform::snprintf(buffer, size, "gamePaused=%i", m_gamePaused);
}

} // namespace GameCore::Messages
