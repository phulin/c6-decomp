#pragma once

namespace GameCore::Reporting::Notification { struct PoolType; }

namespace Simulation::NotificationPools {

struct ChooseArtifactPlayer {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct ChooseBelief {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct ChooseCivic {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct ChooseDragnetPriority {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct ChooseEscapeRoute {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct ChooseCityProduction {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct ChoosePantheon {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct ChooseReligion {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct ChooseTech {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct ClaimGreatPerson {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct ConsiderGovernmentChange {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct ConsiderRazeCity {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct CommandUnits {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct CityRangeAttack {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct FillCivicSlot {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct GiveInfluenceToken {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct PromoteUnit {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct DiplomacySession {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct PlayerDefeated {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct ReciprocalPlayer {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct BoostCivic {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct BoostTech {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct CivicDiscovered {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct TechDiscovered {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct PrideMomentRecorded {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct GovernorAppointment {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct GovernorOpportunity {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct GovernorPromotionNotification {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct GovernorIdleNotification {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct ConsiderDisloyalCity {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct AcknowledgeEmergency {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct EmergencyHappenings {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct DedicationQuest {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct ConsiderCongress {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct CongressInSession {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};
struct CongressResults {
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool);
};

} // namespace Simulation::NotificationPools
