#pragma once

#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/PolicyFavor.hpp"

namespace Simulation::Test::CultureRows {

inline GameCore::Player::TourismLocation Location(int plot, int tourism, int visitors = 0) {
    GameCore::Player::TourismLocation row;
    row.m_iPlotIndex = plot;
    row.m_iLifetimeTourism = tourism;
    if (visitors) row.m_aTouristCounts.push_back({GameCore::PlayerTypes(-1), visitors});
    return row;
}

inline GameCore::Player::CultureBombTrigger Trigger(int building, int district, int improvement,
                                                    bool capture = true) {
    GameCore::Player::CultureBombTrigger row;
    row.m_eBuilding = GameCore::BuildingTypes(building);
    row.m_eDistrict = GameCore::DistrictTypes(district);
    row.m_eImprovement = GameCore::ImprovementTypes(improvement);
    row.m_bCapturesOwnedTerritory = capture;
    return row;
}

inline GameCore::Player::FeatureUnlock Unlock(int feature, int civic) {
    GameCore::Player::FeatureUnlock row;
    row.m_eFeature = GameCore::FeatureTypes(feature);
    row.m_eCivic = GameCore::CivicTypes(civic);
    return row;
}

inline GameCore::Player::TourismIntoFavor TourismFavor(int tourism, int favor) {
    GameCore::Player::TourismIntoFavor row;
    row.m_iTourism = tourism;
    row.m_iFavor = favor;
    return row;
}

inline GameCore::Player::PolicyFavor PolicyFavor(int policy, int favor) {
    GameCore::Player::PolicyFavor row;
    row.m_ePolicy = GameCore::PolicyTypes(policy);
    row.m_iFavorPerTurn = favor;
    return row;
}

inline GameCore::Player::BuildingFavor BuildingFavor(int building, int favor) {
    GameCore::Player::BuildingFavor row;
    row.m_eBuilding = GameCore::BuildingTypes(building);
    row.m_iFavorPerTurn = favor;
    return row;
}

} // namespace Simulation::Test::CultureRows
