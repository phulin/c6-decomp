#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/DiplomacySession.hpp"
#include "GameCore/Reporting/Notification/Decisions.hpp"
#include "Simulation/NotificationPools.hpp"

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2d2cc20
void ForeignCityBecameFreeCity::Unregister(PoolType& pool) { pool.Clear(); }

} // namespace GameCore::Reporting::Notification

namespace Simulation::NotificationPools {

// Linux XP2 RVA 0x2d29530
void ChooseArtifactPlayer::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d296f0
void ChooseBelief::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d29aa0
void ChooseCivic::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d29cd0
void ChooseDragnetPriority::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d29e70
void ChooseEscapeRoute::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d298d0
void ChooseCityProduction::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d2a020
void ChoosePantheon::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d2a220
void ChooseReligion::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d2a400
void ChooseTech::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d2a910
void ClaimGreatPerson::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d2b660
void ConsiderGovernmentChange::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d2b880
void ConsiderRazeCity::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d2ab40
void CommandUnits::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d2a5d0
void CityRangeAttack::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d2ca50
void FillCivicSlot::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d2cde0
void GiveInfluenceToken::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d31ca0
void PromoteUnit::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d2c480
void DiplomacySession::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d31570
void PlayerDefeated::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d31fc0
void ReciprocalPlayer::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d29150
void BoostCivic::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d292f0
void BoostTech::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d2a760
void CivicDiscovered::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d32150
void TechDiscovered::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d31700
void PrideMomentRecorded::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d2cfa0
void GovernorAppointment::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d2d310
void GovernorOpportunity::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d2d4d0
void GovernorPromotionNotification::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d2d150
void GovernorIdleNotification::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d2b470
void ConsiderDisloyalCity::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d28f00
void AcknowledgeEmergency::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d2c840
void EmergencyHappenings::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d2ba60
void DedicationQuest::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d2b240
void ConsiderCongress::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d2ae10
void CongressInSession::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

// Linux XP2 RVA 0x2d2afc0
void CongressResults::Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }

} // namespace Simulation::NotificationPools

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d28f90
void PoolType::Construct() {
    /* XP2 assembly
    0x2d28f90: jmp    1e708a0 <eastl::vector<GameCore::Reporting::Notification::Instance*, eastl::allocator>::vector()@plt>
    */
    ::xp2::unimplemented(0x2d28f90);
}

} // namespace GameCore::Reporting::Notification
