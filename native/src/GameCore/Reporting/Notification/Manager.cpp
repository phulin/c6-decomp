#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Reporting/Notification/DiplomacySession.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"
#include "GameCore/Reporting/Notification/PlayerNotifications.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2d2ef30
void GameCore::Reporting::Notification::Manager::Reset() {
}

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2d2f900
void Manager::RegisterParameters() {
    GameCore::Utilities::RegisterAlias(0xc4d568d1, GameCore::Utilities::MakeHash("Message"));
    GameCore::Utilities::RegisterAlias(0xd0aca1c8, GameCore::Utilities::MakeHash("Summary"));
}

} // namespace GameCore::Reporting::Notification

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2d2ed70
Manager::Manager() = default;

} // namespace GameCore::Reporting::Notification
