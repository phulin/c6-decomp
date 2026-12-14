#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/AI/Diplomatic.hpp"
#include "GameCore/Cache/AI/GrandStrategic.hpp"
#include "GameCore/Cache/AI/InfluenceMap.hpp"
#include "GameCore/Cache/Player/Cities.hpp"
#include "GameCore/Cache/Player/Diplomacy.hpp"
#include "GameCore/Cache/Player/Districts.hpp"
#include "GameCore/Cache/Player/Governors.hpp"
#include "GameCore/Cache/Player/GreatPeoplePoints.hpp"
#include "GameCore/Cache/Player/Improvements.hpp"
#include "GameCore/Cache/Player/Influence.hpp"
#include "GameCore/Cache/Player/Religion.hpp"
#include "GameCore/Cache/Player/Resources.hpp"
#include "GameCore/Cache/Player/Stats.hpp"
#include "GameCore/Cache/Player/Techs.hpp"
#include "GameCore/Cache/Player/Trade.hpp"
#include "GameCore/Cache/Player/Treasury.hpp"
#include "GameCore/Cache/Player/Units.hpp"
#include "GameCore/Cache/Player/WMDs.hpp"

namespace GameCore::Cache::Player {

class InstanceValues {
public:
    // XP2 declaration 0x27e2060
    InstanceValues(GameCore::Cache::Player::Instance * pkParent);
    // XP2 declaration 0x27e33e0
    ~InstanceValues();
private:
    GameCore::Cache::Player::Cities m_kCities;  // 0x0
    GameCore::Cache::Player::Districts m_kDistricts;  // 0x40
    GameCore::Cache::Player::Techs m_kTechs;  // 0x80
    GameCore::Cache::Player::Units m_kUnits;  // 0x198
    // The simulator Culture alias requires a World reference and cannot take pkParent.
    xp2::Type<"GameCore::Cache::Player::Culture"> m_kCulture;  // 0x1d8
    GameCore::Cache::Player::Diplomacy m_kDiplomacy;  // 0x338
    GameCore::Cache::Player::Religion m_kReligion;  // 0x1090
    GameCore::Cache::Player::Resources m_kResources;  // 0x1128
    GameCore::Cache::Player::Trade m_kTrade;  // 0x1220
    GameCore::Cache::Player::Treasury m_kTreasury;  // 0x1260
    GameCore::Cache::Player::WMDs m_kWMDs;  // 0x1340
    GameCore::Cache::Player::Improvements m_kImprovements;  // 0x1360
    GameCore::Cache::Player::Stats m_kStats;  // 0x1380
    GameCore::Cache::Player::GreatPeoplePoints m_kGreatPeoplePoints;  // 0x1418
    GameCore::Cache::Player::Influence m_kInfluence;  // 0x1450
    GameCore::Cache::AI::Diplomatic m_kDiplomaticAI;  // 0x15c8
    GameCore::Cache::AI::GrandStrategic m_kGrandStrategicAI;  // 0x19d0
    GameCore::Cache::AI::InfluenceMap m_kInfluenceMap;  // 0x1a68
    GameCore::Cache::Player::Governors m_kGovernors;  // 0x1a88
};

} // namespace GameCore::Cache::Player
