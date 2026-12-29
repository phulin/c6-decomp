#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Instance; }

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_WMDs.h"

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
