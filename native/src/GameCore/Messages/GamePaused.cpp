#include "GameCore/Messages/GamePaused.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "Platform/Memory.hpp"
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

// Linux XP2 RVA 0x2d23220
bool GameCore::Messages::GamePaused::GetUnreadiesTurn() const {
    return false;
}

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d230d0
GamePaused::GamePaused()
    : BaseMessage(0x49b42291, GetInstanceName()), m_gamePaused(false) {}

const char* GamePaused::ms_szIntanceName = "GamePaused";

// Linux XP2 RVA 0x2d231b0
const char * GamePaused::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d231e0
BaseMessage* GamePaused::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_GamePaused.h",
                28, 51, 0) GamePaused();
}

} // namespace GameCore::Messages
