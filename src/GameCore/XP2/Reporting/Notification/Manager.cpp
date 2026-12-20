#include "GameCore/Reporting/Notification/AcknowledgeEmergency.hpp"
#include "GameCore/Reporting/Notification/BoostCivic.hpp"
#include "GameCore/Reporting/Notification/BoostTech.hpp"
#include "GameCore/Reporting/Notification/ChooseArtifactPlayer.hpp"
#include "GameCore/Reporting/Notification/ChooseBelief.hpp"
#include "GameCore/Reporting/Notification/ChooseCityProduction.hpp"
#include "GameCore/Reporting/Notification/ChooseCivic.hpp"
#include "GameCore/Reporting/Notification/ChooseDragnetPriority.hpp"
#include "GameCore/Reporting/Notification/ChooseEscapeRoute.hpp"
#include "GameCore/Reporting/Notification/ChoosePantheon.hpp"
#include "GameCore/Reporting/Notification/ChooseReligion.hpp"
#include "GameCore/Reporting/Notification/ChooseTech.hpp"
#include "GameCore/Reporting/Notification/CivicDiscovered.hpp"
#include "GameCore/Reporting/Notification/ClaimGreatPerson.hpp"
#include "GameCore/Reporting/Notification/CommandUnits.hpp"
#include "GameCore/Reporting/Notification/CongressInSession.hpp"
#include "GameCore/Reporting/Notification/CongressResults.hpp"
#include "GameCore/Reporting/Notification/ConsiderCongress.hpp"
#include "GameCore/Reporting/Notification/ConsiderDisloyalCity.hpp"
#include "GameCore/Reporting/Notification/ConsiderRazeCity.hpp"
#include "GameCore/Reporting/Notification/DedicationQuest.hpp"
#include "GameCore/Reporting/Notification/DiplomacySession.hpp"
#include "GameCore/Reporting/Notification/EmergencyHappenings.hpp"
#include "GameCore/Reporting/Notification/GiveInfluenceToken.hpp"
#include "GameCore/Reporting/Notification/GovernorAppointment.hpp"
#include "GameCore/Reporting/Notification/GovernorIdleNotification.hpp"
#include "GameCore/Reporting/Notification/GovernorOpportunity.hpp"
#include "GameCore/Reporting/Notification/GovernorPromotionNotification.hpp"
#include "GameCore/Reporting/Notification/PlayerDefeated.hpp"
#include "GameCore/Reporting/Notification/PrideMomentRecorded.hpp"
#include "GameCore/Reporting/Notification/ReciprocalPlayer.hpp"
#include "GameCore/Reporting/Notification/TechDiscovered.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/XP2/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/Decisions.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "GameCore/Reporting/Notification/PromoteUnit.hpp"
#include "Simulation/NotificationPools.hpp"
#include "Simulation/PlayerDecisions.hpp"

namespace GameCore::XP2::Reporting::Notification {

// Linux XP2 RVA 0x2d7bbf0
std::unique_ptr<Manager> Manager::CreateComponent() {
    return std::make_unique<Manager>();
}

// Linux XP2 RVA 0x2d7bc60
Manager::Manager() = default;

// Linux XP2 RVA 0x2d7be20
Manager::~Manager() = default;

// Linux XP2 RVA 0x2d7bc80
void Manager::RegisterNotifications() {
    namespace N = GameCore::Reporting::Notification;
    N::Manager::RegisterNotifications();
    N::ChooseArtifactPlayer::Register(*this);
    N::ChooseBelief::Register(*this);
    N::ChooseCityProduction::Register(*this);
    N::ChooseDragnetPriority::Register(*this);
    N::ChooseEscapeRoute::Register(*this);
    N::ChoosePantheon::Register(*this);
    N::ChooseReligion::Register(*this);
    N::ChooseTech::Register(*this);
    N::ClaimGreatPerson::Register(*this);
    N::CommandUnits::Register(*this);
    N::CityRangeAttack::Register(*this);
    N::FillCivicSlot::Register(*this);
    N::ConsiderGovernmentChange::Register(*this);
    N::ConsiderRazeCity::Register(*this);
    N::ChooseCivic::Register(*this);
    N::GiveInfluenceToken::Register(*this);
    N::PromoteUnit::Register(*this);
    N::DiplomacySession::Register(*this);
    N::PlayerDefeated::Register(*this);
    N::ReciprocalPlayer::Register(*this);
    N::BoostCivic::Register(*this);
    N::BoostTech::Register(*this);
    N::CivicDiscovered::Register(*this);
    N::TechDiscovered::Register(*this);
    N::PrideMomentRecorded::Register(*this);
    N::GovernorAppointment::Register(*this);
    N::GovernorOpportunity::Register(*this);
    N::GovernorPromotionNotification::Register(*this);
    N::GovernorIdleNotification::Register(*this);
    N::ConsiderDisloyalCity::Register(*this);
    N::AcknowledgeEmergency::Register(*this);
    N::EmergencyHappenings::Register(*this);
    N::CommemorationAvailable::Register(*this);
    N::DedicationQuest::Register(*this);
    N::ForeignCityBecameFreeCity::Register(*this);
    N::ConsiderCongress::Register(*this);
    N::CongressInSession::Register(*this);
    N::CongressResults::Register(*this);
}

// Linux XP2 RVA 0x2d7bd50
void Manager::UnregisterNotifications() {
    GameCore::Reporting::Notification::Manager::UnregisterNotifications();
    const auto clear = [this](Simulation::DecisionType kind, void (*release)(GameCore::Reporting::Notification::PoolType&)) {
        if (const auto it = pools.find(kind); it != pools.end() && it->second) release(*it->second);
    };
    clear(Simulation::DecisionType::ChooseArtifactPlayer, Simulation::NotificationPools::ChooseArtifactPlayer::Unregister);
    clear(Simulation::DecisionType::ChooseBelief, Simulation::NotificationPools::ChooseBelief::Unregister);
    clear(Simulation::DecisionType::ChooseCivic, Simulation::NotificationPools::ChooseCivic::Unregister);
    clear(Simulation::DecisionType::ChooseDragnetPriority, Simulation::NotificationPools::ChooseDragnetPriority::Unregister);
    clear(Simulation::DecisionType::ChooseEscapeRoute, Simulation::NotificationPools::ChooseEscapeRoute::Unregister);
    clear(Simulation::DecisionType::ChooseCityProduction, Simulation::NotificationPools::ChooseCityProduction::Unregister);
    clear(Simulation::DecisionType::ChoosePantheon, Simulation::NotificationPools::ChoosePantheon::Unregister);
    clear(Simulation::DecisionType::ChooseReligion, Simulation::NotificationPools::ChooseReligion::Unregister);
    clear(Simulation::DecisionType::ChooseTech, Simulation::NotificationPools::ChooseTech::Unregister);
    clear(Simulation::DecisionType::ClaimGreatPerson, Simulation::NotificationPools::ClaimGreatPerson::Unregister);
    clear(Simulation::DecisionType::ConsiderGovernmentChange, Simulation::NotificationPools::ConsiderGovernmentChange::Unregister);
    clear(Simulation::DecisionType::ConsiderRazeCity, Simulation::NotificationPools::ConsiderRazeCity::Unregister);
    clear(Simulation::DecisionType::CommandUnits, Simulation::NotificationPools::CommandUnits::Unregister);
    clear(Simulation::DecisionType::CityRangeAttack, Simulation::NotificationPools::CityRangeAttack::Unregister);
    clear(Simulation::DecisionType::FillCivicSlot, Simulation::NotificationPools::FillCivicSlot::Unregister);
    clear(Simulation::DecisionType::GiveInfluenceToken, Simulation::NotificationPools::GiveInfluenceToken::Unregister);
    clear(Simulation::DecisionType::PromoteUnit, Simulation::NotificationPools::PromoteUnit::Unregister);
    clear(Simulation::DecisionType::DiplomacySession, Simulation::NotificationPools::DiplomacySession::Unregister);
    clear(Simulation::DecisionType::PlayerDefeated, Simulation::NotificationPools::PlayerDefeated::Unregister);
    clear(static_cast<Simulation::DecisionType>(0x492b0432u), Simulation::NotificationPools::ReciprocalPlayer::Unregister);
    clear(static_cast<Simulation::DecisionType>(0xf94c970du), Simulation::NotificationPools::BoostCivic::Unregister);
    clear(static_cast<Simulation::DecisionType>(0x223fbe46u), Simulation::NotificationPools::BoostTech::Unregister);
    clear(static_cast<Simulation::DecisionType>(0xb73826b0u), Simulation::NotificationPools::CivicDiscovered::Unregister);
    clear(static_cast<Simulation::DecisionType>(0x715a6581u), Simulation::NotificationPools::TechDiscovered::Unregister);
    clear(static_cast<Simulation::DecisionType>(0x0c19b649u), Simulation::NotificationPools::PrideMomentRecorded::Unregister);
    clear(Simulation::DecisionType::GovernorAppointment, Simulation::NotificationPools::GovernorAppointment::Unregister);
    clear(Simulation::DecisionType::GovernorOpportunity, Simulation::NotificationPools::GovernorOpportunity::Unregister);
    clear(Simulation::DecisionType::GovernorPromotionNotification, Simulation::NotificationPools::GovernorPromotionNotification::Unregister);
    clear(Simulation::DecisionType::GovernorIdleNotification, Simulation::NotificationPools::GovernorIdleNotification::Unregister);
    clear(Simulation::DecisionType::ConsiderDisloyalCity, Simulation::NotificationPools::ConsiderDisloyalCity::Unregister);
    clear(Simulation::DecisionType::AcknowledgeEmergency, Simulation::NotificationPools::AcknowledgeEmergency::Unregister);
    clear(static_cast<Simulation::DecisionType>(0xb5dc4ce3u), Simulation::NotificationPools::EmergencyHappenings::Unregister);
    clear(Simulation::DecisionType::CommemorationAvailable, GameCore::Reporting::Notification::CommemorationAvailable::Unregister);
    clear(static_cast<Simulation::DecisionType>(0xb620cc6au), Simulation::NotificationPools::DedicationQuest::Unregister);
    clear(Simulation::DecisionType::ForeignCityBecameFreeCity, GameCore::Reporting::Notification::ForeignCityBecameFreeCity::Unregister);
    clear(Simulation::DecisionType::ConsiderCongress, Simulation::NotificationPools::ConsiderCongress::Unregister);
    clear(Simulation::DecisionType::CongressInSession, Simulation::NotificationPools::CongressInSession::Unregister);
    clear(Simulation::DecisionType::CongressResults, Simulation::NotificationPools::CongressResults::Unregister);
}

} // namespace GameCore::XP2::Reporting::Notification
