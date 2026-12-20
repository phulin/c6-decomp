#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Embassy.hpp"
#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Messages/DiplomacyAction.hpp"
#include "GameCore/Messages/DiplomacySession.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/MemoryOStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2d22840
bool GameCore::Messages::DiplomacyDeal::GetUnreadiesTurn() const {
    return false;
}

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d22760
const char * DiplomacyDeal::GetInstanceName() { return "DiplomacyDeal"; }

} // namespace GameCore::Messages
