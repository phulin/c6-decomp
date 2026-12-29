#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerStats.parts/PlayerStats.auto.inl"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.parts/ICvUnknown.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerStats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerStats.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c904c0
int PlayerStats::GetFertilityAddedByFloods() const {
    return m_Stats.GetFertilityAddedByFloods();
}

// Linux XP2 RVA 0x2c90500
int PlayerStats::GetFertilityAddedByStorms() const {
    return m_Stats.GetFertilityAddedByStorms();
}

// Linux XP2 RVA 0x2c90540
int PlayerStats::GetFertilityAddedByVolcanos() const {
    return m_Stats.GetFertilityAddedByVolcanos();
}

// Linux XP2 RVA 0x2c904a0
int PlayerStats::GetPopulationLostByDroughts() const {
    return m_Stats.GetPopulationLostByDroughts();
}

// Linux XP2 RVA 0x2c904e0
int PlayerStats::GetPopulationLostByFloods() const {
    return m_Stats.GetPopulationLostByFloods();
}

// Linux XP2 RVA 0x2c90520
int PlayerStats::GetPopulationLostByStorms() const {
    return m_Stats.GetPopulationLostByStorms();
}

// Linux XP2 RVA 0x2c90560
int PlayerStats::GetPopulationLostByVolcanos() const {
    return m_Stats.GetPopulationLostByVolcanos();
}

// Linux XP2 RVA 0x2c90490
int PlayerStats::GetTilesDamagedByDroughts() const {
    return m_Stats.GetTilesDamagedByDroughts();
}

// Linux XP2 RVA 0x2c904d0
int PlayerStats::GetTilesDamagedByFloods() const {
    return m_Stats.GetTilesDamagedByFloods();
}

// Linux XP2 RVA 0x2c90510
int PlayerStats::GetTilesDamagedByStorms() const {
    return m_Stats.GetTilesDamagedByStorms();
}

// Linux XP2 RVA 0x2c90550
int PlayerStats::GetTilesDamagedByVolcanos() const {
    return m_Stats.GetTilesDamagedByVolcanos();
}

// Linux XP2 RVA 0x2c90430
int PlayerStats::GetTotalCitiesGainedFromDisloyalty() const {
    return m_Stats.GetTotalCitiesGainedFromDisloyalty();
}

// Linux XP2 RVA 0x2c90420
int PlayerStats::GetTotalCitiesLostToDisloyalty() const {
    return m_Stats.GetTotalCitiesLostToDisloyalty();
}

// Linux XP2 RVA 0x2c90470
int PlayerStats::GetTotalGovernorAssignments() const {
    return m_Stats.GetTotalGovernorAssignments();
}

// Linux XP2 RVA 0x2c90460
int PlayerStats::GetTotalGovernorsAppointed() const {
    return m_Stats.GetTotalGovernorsAppointed();
}

// Linux XP2 RVA 0x2c90440
int PlayerStats::GetTotalNumberOfAlliancesFormed() const {
    return m_Stats.GetTotalNumberOfAlliancesFormed();
}

// Linux XP2 RVA 0x2c90450
int PlayerStats::GetTotalNumberOfEmergencyAlliancesFormed() const {
    return m_Stats.GetTotalNumberOfEmergencyAlliancesFormed();
}

// Linux XP2 RVA 0x2c904b0
int PlayerStats::GetUnitsKilledByDroughts() const {
    return m_Stats.GetUnitsKilledByDroughts();
}

// Linux XP2 RVA 0x2c904f0
int PlayerStats::GetUnitsKilledByFloods() const {
    return m_Stats.GetUnitsKilledByFloods();
}

// Linux XP2 RVA 0x2c90530
int PlayerStats::GetUnitsKilledByStorms() const {
    return m_Stats.GetUnitsKilledByStorms();
}

// Linux XP2 RVA 0x2c90570
int PlayerStats::GetUnitsKilledByVolcanos() const {
    return m_Stats.GetUnitsKilledByVolcanos();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c90410
void PlayerStats::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c90480
int PlayerStats::GetFertilityAddedByDroughts() const {
    return m_Stats.GetFertilityAddedByDroughts();
}

// Linux XP2 RVA 0x2c903b0
void * PlayerStats::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::IPlayerStats1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c905a0
unsigned int PlayerStats::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

PlayerStats::PlayerStats(const GameCore::Player::Stats & stats) : m_uiRefCount(1), m_Stats(stats) {}

} // namespace GameCore::Exports
