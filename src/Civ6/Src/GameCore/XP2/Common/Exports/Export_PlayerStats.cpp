#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerStats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerStats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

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

PlayerStats::PlayerStats(const GameCore::Player::Stats & stats) : m_uiRefCount(1), m_Stats(stats) {}

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameClimateManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameCulture.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameEras.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameHistoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameStats.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameTechs.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapFeature.h"
#include "Civ6/Src/GameCore/Core/Exports/Export_MapImprovement.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerCulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerGovernors.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitOperations.h"

namespace GameCore::Exports {

void PlayerStats::operator delete(void* p) { Context::Free(p); }

// Linux XP2 RVA 0x2c90370
void* PlayerStats::operator new(size_t bytes) { return Context::Allocate(bytes); }

} // namespace GameCore::Exports
