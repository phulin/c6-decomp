#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Player {

class InstanceValues {
public:
    // XP2 declaration 0x27e2060
    InstanceValues(GameCore::Cache::Player::Instance * pkParent);
    // XP2 declaration 0x27e33e0
    ~InstanceValues();
private:
    xp2::Type<"GameCore::Cache::Player::Cities"> m_kCities;  // 0x0
    xp2::Type<"GameCore::Cache::Player::Districts"> m_kDistricts;  // 0x40
    xp2::Type<"GameCore::Cache::Player::Techs"> m_kTechs;  // 0x80
    xp2::Type<"GameCore::Cache::Player::Units"> m_kUnits;  // 0x198
    xp2::Type<"GameCore::Cache::Player::Culture"> m_kCulture;  // 0x1d8
    xp2::Type<"GameCore::Cache::Player::Diplomacy"> m_kDiplomacy;  // 0x338
    xp2::Type<"GameCore::Cache::Player::Religion"> m_kReligion;  // 0x1090
    xp2::Type<"GameCore::Cache::Player::Resources"> m_kResources;  // 0x1128
    xp2::Type<"GameCore::Cache::Player::Trade"> m_kTrade;  // 0x1220
    xp2::Type<"GameCore::Cache::Player::Treasury"> m_kTreasury;  // 0x1260
    xp2::Type<"GameCore::Cache::Player::WMDs"> m_kWMDs;  // 0x1340
    xp2::Type<"GameCore::Cache::Player::Improvements"> m_kImprovements;  // 0x1360
    xp2::Type<"GameCore::Cache::Player::Stats"> m_kStats;  // 0x1380
    xp2::Type<"GameCore::Cache::Player::GreatPeoplePoints"> m_kGreatPeoplePoints;  // 0x1418
    xp2::Type<"GameCore::Cache::Player::Influence"> m_kInfluence;  // 0x1450
    xp2::Type<"GameCore::Cache::AI::Diplomatic"> m_kDiplomaticAI;  // 0x15c8
    xp2::Type<"GameCore::Cache::AI::GrandStrategic"> m_kGrandStrategicAI;  // 0x19d0
    xp2::Type<"GameCore::Cache::AI::InfluenceMap"> m_kInfluenceMap;  // 0x1a68
    xp2::Type<"GameCore::Cache::Player::Governors"> m_kGovernors;  // 0x1a88
};

} // namespace xp2::GameCore::Cache::Player
