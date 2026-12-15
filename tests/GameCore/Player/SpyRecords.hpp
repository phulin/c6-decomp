#pragma once

#include "GameCore/Player/CapturedSpy.hpp"
#include "GameCore/Player/Espionage.hpp"

namespace SpyRecords {

inline auto Promotions(std::initializer_list<int> indices) {
    ::Types::Vector<GameCore::UnitPromotionTypes, ::Types::LinearAlloc::Default<1, 0>> result;
    for (int index : indices) result.push_back(GameCore::UnitPromotionTypes(index));
    return result;
}

inline GameCore::Player::CapturedSpy Captive(int owner, unsigned type, int name, int level,
                                            std::initializer_list<int> promotions = {}, int single = -1) {
    GameCore::Player::CapturedSpy spy;
    spy.m_eOwningPlayer = GameCore::PlayerTypes(owner);
    spy.m_eUnitTypeHash = type;
    spy.m_iNameIndex = name;
    spy.m_iLevel = level;
    spy.m_ePromotion = GameCore::UnitPromotionTypes(single);
    spy.m_ePromotions = Promotions(promotions);
    return spy;
}

inline GameCore::Player::OffMapSpy Traveler(unsigned type, int name, int level = 1, int experience = 0,
                                           int turn = 0, unsigned controller = UINT32_MAX,
                                           GameCore::PlotCoord location = GameCore::PlotCoord::Default(),
                                           int owner = -1, std::initializer_list<int> promotions = {},
                                           unsigned old_id = UINT32_MAX) {
    GameCore::Player::OffMapSpy spy;
    spy.m_eUnitTypeHash = type;
    spy.m_iNameIndex = name;
    spy.m_iLevel = level;
    spy.m_iExperiencePoints = experience;
    spy.m_iReturnTurn = turn;
    spy.m_aiController = controller;
    spy.m_kReturnLocation = location;
    spy.m_eReturnCityOwner = GameCore::PlayerTypes(owner);
    spy.m_ePromotions = Promotions(promotions);
    spy.m_iOldUnitID = old_id;
    return spy;
}

inline GameCore::Player::CityWithSources Source(Simulation::WorkerCityID city, int turn) {
    GameCore::Player::CityWithSources source;
    source.m_ePlayer = GameCore::PlayerTypes(city.owner);
    source.m_uiID = city.id;
    source.m_iExpireTurn = turn;
    return source;
}

} // namespace SpyRecords

namespace GameCore::Player {

inline bool operator==(const CityWithSources& a, const CityWithSources& b) {
    return a.m_ePlayer == b.m_ePlayer && a.m_uiID == b.m_uiID && a.m_iExpireTurn == b.m_iExpireTurn;
}

inline bool operator==(const OffMapSpy& a, const OffMapSpy& b) {
    return a.m_eUnitTypeHash == b.m_eUnitTypeHash && a.m_iNameIndex == b.m_iNameIndex &&
           a.m_iLevel == b.m_iLevel && a.m_iExperiencePoints == b.m_iExperiencePoints &&
           a.m_iReturnTurn == b.m_iReturnTurn && a.m_aiController == b.m_aiController &&
           a.m_kReturnLocation == b.m_kReturnLocation && a.m_eReturnCityOwner == b.m_eReturnCityOwner &&
           std::ranges::equal(a.m_ePromotions, b.m_ePromotions) && a.m_iOldUnitID == b.m_iOldUnitID;
}

} // namespace GameCore::Player
