#include "Civ6/Src/GameCore/XP2/Target/Target_Notification_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_AcknowledgeEmergency.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_BoostCivic.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_BoostTech.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChooseArtifactPlayer.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChooseBelief.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChooseCityProduction.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChooseCivic.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChooseDragnetPriority.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChooseEscapeRoute.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChoosePantheon.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChooseReligion.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChooseTech.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_CityRangeAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_CommemorationAvailable.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_CivicDiscovered.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ClaimGreatPerson.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_CommandUnits.h"
#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_CongressInSession.h"
#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_CongressResults.h"
#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_ConsiderCongress.h"
#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_ConsiderDisloyalCity.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ConsiderGovernmentChange.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ConsiderRazeCity.h"
#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_DedicationQuest.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_DiplomacySession.h"
#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_EmergencyHappenings.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_FillCivicSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_ForeignCityBecameFreeCity.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_GiveInfluenceToken.h"
#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_GovernorAppointment.h"
#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_GovernorIdle.h"
#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_GovernorOpportunity.h"
#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_GovernorPromotion.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_PlayerDefeated.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_PrideMomentRecorded.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_PromoteUnit.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ReciprocalPlayer.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_TechDiscovered.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"

namespace GameCore::XP2::Reporting::Notification {

constexpr const char * source =
    C6_GAME_FILE(R"(XP2\Target\Target_Notification_Manager.cpp)", "XP2/Target/Target_Notification_Manager.cpp");

// Linux XP2 RVA 0x2d7bbf0
Manager * Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(), source, 54, 51, 0) Manager();
}

// Linux XP2 RVA 0x2d7bc80
void Manager::RegisterNotifications() {
    GameCore::Reporting::Notification::Manager::RegisterNotifications();
    GameCore::Reporting::Notification::ChooseArtifactPlayer::Register();
    GameCore::Reporting::Notification::ChooseBelief::Register();
    GameCore::Reporting::Notification::ChooseCityProduction::Register();
    GameCore::Reporting::Notification::ChooseDragnetPriority::Register();
    GameCore::Reporting::Notification::ChooseEscapeRoute::Register();
    GameCore::Reporting::Notification::ChoosePantheon::Register();
    GameCore::Reporting::Notification::ChooseReligion::Register();
    GameCore::Reporting::Notification::ChooseTech::Register();
    GameCore::Reporting::Notification::ClaimGreatPerson::Register();
    GameCore::Reporting::Notification::CommandUnits::Register();
    GameCore::Reporting::Notification::CityRangeAttack::Register();
    GameCore::Reporting::Notification::FillCivicSlot::Register();
    GameCore::Reporting::Notification::ConsiderGovernmentChange::Register();
    GameCore::Reporting::Notification::ConsiderRazeCity::Register();
    GameCore::Reporting::Notification::ChooseCivic::Register();
    GameCore::Reporting::Notification::GiveInfluenceToken::Register();
    GameCore::Reporting::Notification::PromoteUnit::Register();
    GameCore::Reporting::Notification::DiplomacySession::Register();
    GameCore::Reporting::Notification::PlayerDefeated::Register();
    GameCore::Reporting::Notification::ReciprocalPlayer::Register();
    GameCore::Reporting::Notification::BoostCivic::Register();
    GameCore::Reporting::Notification::BoostTech::Register();
    GameCore::Reporting::Notification::CivicDiscovered::Register();
    GameCore::Reporting::Notification::TechDiscovered::Register();
    GameCore::Reporting::Notification::PrideMomentRecorded::Register();
    GameCore::Reporting::Notification::GovernorAppointment::Register();
    GameCore::Reporting::Notification::GovernorOpportunity::Register();
    GameCore::Reporting::Notification::GovernorPromotionNotification::Register();
    GameCore::Reporting::Notification::GovernorIdleNotification::Register();
    GameCore::Reporting::Notification::ConsiderDisloyalCity::Register();
    GameCore::Reporting::Notification::AcknowledgeEmergency::Register();
    GameCore::Reporting::Notification::EmergencyHappenings::Register();
    GameCore::Reporting::Notification::CommemorationAvailable::Register();
    GameCore::Reporting::Notification::DedicationQuest::Register();
    GameCore::Reporting::Notification::ForeignCityBecameFreeCity::Register();
    GameCore::Reporting::Notification::ConsiderCongress::Register();
    GameCore::Reporting::Notification::CongressInSession::Register();
    GameCore::Reporting::Notification::CongressResults::Register();
}

// Linux XP2 RVA 0x2d7bd50
void Manager::UnregisterNotifications() {
    GameCore::Reporting::Notification::Manager::UnregisterNotifications();
    GameCore::Reporting::Notification::ChooseArtifactPlayer::Unregister();
    GameCore::Reporting::Notification::ChooseBelief::Unregister();
    GameCore::Reporting::Notification::ChooseCivic::Unregister();
    GameCore::Reporting::Notification::ChooseDragnetPriority::Unregister();
    GameCore::Reporting::Notification::ChooseEscapeRoute::Unregister();
    GameCore::Reporting::Notification::ChooseCityProduction::Unregister();
    GameCore::Reporting::Notification::ChoosePantheon::Unregister();
    GameCore::Reporting::Notification::ChooseReligion::Unregister();
    GameCore::Reporting::Notification::ChooseTech::Unregister();
    GameCore::Reporting::Notification::ClaimGreatPerson::Unregister();
    GameCore::Reporting::Notification::ConsiderGovernmentChange::Unregister();
    GameCore::Reporting::Notification::ConsiderRazeCity::Unregister();
    GameCore::Reporting::Notification::CommandUnits::Unregister();
    GameCore::Reporting::Notification::CityRangeAttack::Unregister();
    GameCore::Reporting::Notification::FillCivicSlot::Unregister();
    GameCore::Reporting::Notification::GiveInfluenceToken::Unregister();
    GameCore::Reporting::Notification::PromoteUnit::Unregister();
    GameCore::Reporting::Notification::DiplomacySession::Unregister();
    GameCore::Reporting::Notification::PlayerDefeated::Unregister();
    GameCore::Reporting::Notification::ReciprocalPlayer::Unregister();
    GameCore::Reporting::Notification::BoostCivic::Unregister();
    GameCore::Reporting::Notification::BoostTech::Unregister();
    GameCore::Reporting::Notification::CivicDiscovered::Unregister();
    GameCore::Reporting::Notification::TechDiscovered::Unregister();
    GameCore::Reporting::Notification::PrideMomentRecorded::Unregister();
    GameCore::Reporting::Notification::GovernorAppointment::Unregister();
    GameCore::Reporting::Notification::GovernorOpportunity::Unregister();
    GameCore::Reporting::Notification::GovernorPromotionNotification::Unregister();
    GameCore::Reporting::Notification::GovernorIdleNotification::Unregister();
    GameCore::Reporting::Notification::ConsiderDisloyalCity::Unregister();
    GameCore::Reporting::Notification::AcknowledgeEmergency::Unregister();
    GameCore::Reporting::Notification::EmergencyHappenings::Unregister();
    GameCore::Reporting::Notification::CommemorationAvailable::Unregister();
    GameCore::Reporting::Notification::DedicationQuest::Unregister();
    GameCore::Reporting::Notification::ForeignCityBecameFreeCity::Unregister();
    GameCore::Reporting::Notification::ConsiderCongress::Unregister();
    GameCore::Reporting::Notification::CongressInSession::Unregister();
    GameCore::Reporting::Notification::CongressResults::Unregister();
}

} // namespace GameCore::XP2::Reporting::Notification

namespace GameCore::XP2::Reporting::Notification {

Manager::Manager() = default;

} // namespace GameCore::XP2::Reporting::Notification
