#pragma once

#include "GameCore/Player/Religion.hpp"

namespace GameCore::Player {

// Borrow the raw archive fields for the player stream without marking them dirty.
struct Religion::ArchiveValues {
    Religion& player;
    int& faith_rate_change = player.m_xFaithRateChange.m_value.raw;
    int& beliefs_earned = player.m_iNumBeliefsEarned.m_value;
    int& great_person_founder = player.m_eGreatPersonFounder.m_value;
    Simulation::PlotCoord& holy_city = player.m_kHolyCityCoord.m_value;
    std::vector<Simulation::Religion::BeliefYield>& belief_yields = player.m_BeliefYields.m_value;
    std::vector<Simulation::WorshipModifier>& worship_modifiers = player.m_BuildingYieldModifiers.m_value;
    int& building_discount = player.m_iReligionBuildingDiscount.m_value;
    int& spread_distance = player.m_iSpreadDistance.m_value;
    int& combat_loss = player.m_iCombatLoss.m_value;
    int& launched_inquisition = player.m_bInquisition.m_value;
    bool& all_follower_beliefs = player.m_bGainsAllFollowerBeliefs.m_value;
    bool& majority_founder_belief = player.m_bFounderBeliefOfMajorityReligion.m_value;
    int& faith_per_peaceful_founder = player.m_iFaithPerPeacefulReligionFounder.m_value;
    int& spread_modifier = player.m_iSpreadMultiplier.m_value;
    int& spread_tech = player.m_eSpreadEnhancingTech.m_value;
    int& tech_modifier = player.m_iTechEnabledSpreadMultiplier.m_value;
    int& natural_wonder_relic = player.m_iNaturalWonderRelic.m_value;
    int& dispersal_faith = player.m_iFaithFromDispersal.m_value;
    int& great_person_pressure = player.m_iReligiousPressurePerGreatPersonActivated.m_value;
    int& start_inquisition_charges = player.m_iStartInquisitionCharges.m_value;
    int& trade_destination = player.m_iSpreadTradeRoutePressureDestinationModifier.m_value;
    int& trade_origin = player.m_iSpreadTradeRoutePressureOriginModifier.m_value;
    int& faith_harvest = player.m_iAddFaithHarvestModifier.m_value;
    int& faith_chop = player.m_iAddFaithChopModifier.m_value;
    int& faith_barbarian_plunder = player.m_iAddFaithBarbarianPlunderModifier.m_value;
    int& adopts_ally_religions = player.m_bAdoptsAllyFoundedReligions.m_value;
    int& ally_capital_as_holy_city = player.m_bTreatAllyCapitalAsHolyCity.m_value;
    int& holy_sites_as_holy_cities = player.m_bTreatHolySitesAsHolyCity.m_value;
    WallAttackClasses& strength_by_religion = player.m_aUnitsReligionStrengthByReligion.m_value;
};

} // namespace GameCore::Player
