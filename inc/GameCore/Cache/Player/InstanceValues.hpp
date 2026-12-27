#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Player { class Instance; }

#include "GameCore/Cache/AI/Diplomatic.hpp"
#include "GameCore/Cache/AI/GrandStrategic.hpp"
#include "GameCore/Cache/AI/InfluenceMap.hpp"
#include "GameCore/Cache/Player/Cities.hpp"
#include "GameCore/Cache/Player/Culture.hpp"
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
    GameCore::Cache::Player::Cities m_kCities;
    GameCore::Cache::Player::Districts m_kDistricts;
    GameCore::Cache::Player::Techs m_kTechs;
    GameCore::Cache::Player::Units m_kUnits;
    GameCore::Cache::Player::Culture m_kCulture;
    GameCore::Cache::Player::Diplomacy m_kDiplomacy;
    GameCore::Cache::Player::Religion m_kReligion;
    GameCore::Cache::Player::Resources m_kResources;
    GameCore::Cache::Player::Trade m_kTrade;
    GameCore::Cache::Player::Treasury m_kTreasury;
    GameCore::Cache::Player::WMDs m_kWMDs;
    GameCore::Cache::Player::Improvements m_kImprovements;
    GameCore::Cache::Player::Stats m_kStats;
    GameCore::Cache::Player::GreatPeoplePoints m_kGreatPeoplePoints;
    GameCore::Cache::Player::Influence m_kInfluence;
    GameCore::Cache::AI::Diplomatic m_kDiplomaticAI;
    GameCore::Cache::AI::GrandStrategic m_kGrandStrategicAI;
    GameCore::Cache::AI::InfluenceMap m_kInfluenceMap;
    GameCore::Cache::Player::Governors m_kGovernors;
    // XP2 declaration 0x27e2060
    InstanceValues(GameCore::Cache::Player::Instance * pkParent);
};

} // namespace GameCore::Cache::Player
