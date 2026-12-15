#include "GameCore/Quests/Manager.hpp"
#include "GameCore/XP2/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification.hpp"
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
    /* XP2 assembly
    0x2d7bc80: push   rax
    0x2d7bc81: call   1e235f0 <GameCore::Reporting::Notification::Manager::RegisterNotifications()@plt>
    0x2d7bc86: call   1e31af0 <GameCore::Reporting::Notification::ChooseArtifactPlayer::Register()@plt>
    0x2d7bc8b: call   1f48c00 <GameCore::Reporting::Notification::ChooseBelief::Register()@plt>
    0x2d7bc90: call   1e9b350 <GameCore::Reporting::Notification::ChooseCityProduction::Register()@plt>
    0x2d7bc95: call   1ead290 <GameCore::Reporting::Notification::ChooseDragnetPriority::Register()@plt>
    0x2d7bc9a: call   1f7b1e0 <GameCore::Reporting::Notification::ChooseEscapeRoute::Register()@plt>
    0x2d7bc9f: call   1f31fe0 <GameCore::Reporting::Notification::ChoosePantheon::Register()@plt>
    0x2d7bca4: call   1fb2b00 <GameCore::Reporting::Notification::ChooseReligion::Register()@plt>
    0x2d7bca9: call   1ee9d20 <GameCore::Reporting::Notification::ChooseTech::Register()@plt>
    0x2d7bcae: call   1eb78d0 <GameCore::Reporting::Notification::ClaimGreatPerson::Register()@plt>
    0x2d7bcb3: call   1e8a720 <GameCore::Reporting::Notification::CommandUnits::Register()@plt>
    0x2d7bcb8: call   1f1cf10 <GameCore::Reporting::Notification::CityRangeAttack::Register()@plt>
    0x2d7bcbd: call   1e1c840 <GameCore::Reporting::Notification::FillCivicSlot::Register()@plt>
    0x2d7bcc2: call   1f12460 <GameCore::Reporting::Notification::ConsiderGovernmentChange::Register()@plt>
    0x2d7bcc7: call   1f764a0 <GameCore::Reporting::Notification::ConsiderRazeCity::Register()@plt>
    0x2d7bccc: call   1eae5d0 <GameCore::Reporting::Notification::ChooseCivic::Register()@plt>
    0x2d7bcd1: call   1e37cf0 <GameCore::Reporting::Notification::GiveInfluenceToken::Register()@plt>
    0x2d7bcd6: call   1f64fe0 <GameCore::Reporting::Notification::PromoteUnit::Register()@plt>
    0x2d7bcdb: call   1ea2ce0 <GameCore::Reporting::Notification::DiplomacySession::Register()@plt>
    0x2d7bce0: call   1f92410 <GameCore::Reporting::Notification::PlayerDefeated::Register()@plt>
    0x2d7bce5: call   1ef02c0 <GameCore::Reporting::Notification::ReciprocalPlayer::Register()@plt>
    0x2d7bcea: call   1e7ce30 <GameCore::Reporting::Notification::BoostCivic::Register()@plt>
    0x2d7bcef: call   1ef70f0 <GameCore::Reporting::Notification::BoostTech::Register()@plt>
    0x2d7bcf4: call   1f3f5a0 <GameCore::Reporting::Notification::CivicDiscovered::Register()@plt>
    0x2d7bcf9: call   1f49970 <GameCore::Reporting::Notification::TechDiscovered::Register()@plt>
    0x2d7bcfe: call   1f0e700 <GameCore::Reporting::Notification::PrideMomentRecorded::Register()@plt>
    0x2d7bd03: call   1f4ee70 <GameCore::Reporting::Notification::GovernorAppointment::Register()@plt>
    0x2d7bd08: call   1fad820 <GameCore::Reporting::Notification::GovernorOpportunity::Register()@plt>
    0x2d7bd0d: call   1ec0570 <GameCore::Reporting::Notification::GovernorPromotionNotification::Register()@plt>
    0x2d7bd12: call   1f37c30 <GameCore::Reporting::Notification::GovernorIdleNotification::Register()@plt>
    0x2d7bd17: call   1f23f10 <GameCore::Reporting::Notification::ConsiderDisloyalCity::Register()@plt>
    0x2d7bd1c: call   1f77fc0 <GameCore::Reporting::Notification::AcknowledgeEmergency::Register()@plt>
    0x2d7bd21: call   1f38570 <GameCore::Reporting::Notification::EmergencyHappenings::Register()@plt>
    0x2d7bd26: call   1eb5c20 <GameCore::Reporting::Notification::CommemorationAvailable::Register()@plt>
    0x2d7bd2b: call   1f65010 <GameCore::Reporting::Notification::DedicationQuest::Register()@plt>
    0x2d7bd30: call   1e0bee0 <GameCore::Reporting::Notification::ForeignCityBecameFreeCity::Register()@plt>
    0x2d7bd35: call   1e74180 <GameCore::Reporting::Notification::ConsiderCongress::Register()@plt>
    0x2d7bd3a: call   1ef12c0 <GameCore::Reporting::Notification::CongressInSession::Register()@plt>
    0x2d7bd3f: pop    rax
    0x2d7bd40: jmp    1e232b0 <GameCore::Reporting::Notification::CongressResults::Register()@plt>
    */
    using Simulation::DecisionType;
    using GameCore::Reporting::Notification::PoolType;
    using GameCore::Reporting::Notification::Instance;
    GameCore::Reporting::Notification::Manager::RegisterNotifications();
    const auto install = [this](DecisionType kind) {
        auto pool = std::make_shared<PoolType>();
        pools[kind] = pool;
        Register(kind, [pool](const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
                             const Simulation::NotificationRequest& request) {
            return Instance::Create(pool, definition, player, false, request);
        });
    };
    for (auto kind : {DecisionType::ChooseArtifactPlayer, DecisionType::ChooseBelief, DecisionType::ChooseCityProduction,
                      DecisionType::ChooseDragnetPriority, DecisionType::ChooseEscapeRoute, DecisionType::ChoosePantheon,
                      DecisionType::ChooseReligion, DecisionType::ChooseTech, DecisionType::ClaimGreatPerson,
                      DecisionType::CommandUnits, DecisionType::CityRangeAttack, DecisionType::FillCivicSlot,
                      DecisionType::ConsiderGovernmentChange, DecisionType::ConsiderRazeCity, DecisionType::ChooseCivic,
                      DecisionType::GiveInfluenceToken}) install(kind);
    GameCore::Reporting::Notification::PromoteUnit::Register(*this);
    install(DecisionType::PlayerDefeated);
    Simulation::Reporting::RegisterDuplicateChecks(*this);
    for (auto kind : {DecisionType::GovernorAppointment, DecisionType::GovernorOpportunity,
                      DecisionType::GovernorPromotionNotification, DecisionType::GovernorIdleNotification,
                      DecisionType::ConsiderDisloyalCity, DecisionType::AcknowledgeEmergency,
                      DecisionType::CommemorationAvailable, DecisionType::ForeignCityBecameFreeCity,
                      DecisionType::ConsiderCongress, DecisionType::CongressInSession, DecisionType::CongressResults})
        install(kind);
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
