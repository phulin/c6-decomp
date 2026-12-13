#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Player::InstanceValues
namespace GameCore::Cache::Player {
class InstanceValues {
public:
    // XP2 declaration 0x27e33e0
    ~InstanceValues();
    // XP2 declaration 0x27e2060
    InstanceValues(GameCore::Cache::Player::Instance * pkParent);
    GameCore::Cache::Player::Cities m_kCities;  // offset 0x0
    GameCore::Cache::Player::Districts m_kDistricts;  // offset 0x40
    GameCore::Cache::Player::Techs m_kTechs;  // offset 0x80
    GameCore::Cache::Player::Units m_kUnits;  // offset 0x198
    GameCore::Cache::Player::Culture m_kCulture;  // offset 0x1d8
    GameCore::Cache::Player::Diplomacy m_kDiplomacy;  // offset 0x338
    GameCore::Cache::Player::Religion m_kReligion;  // offset 0x1090
    GameCore::Cache::Player::Resources m_kResources;  // offset 0x1128
    GameCore::Cache::Player::Trade m_kTrade;  // offset 0x1220
    GameCore::Cache::Player::Treasury m_kTreasury;  // offset 0x1260
    GameCore::Cache::Player::WMDs m_kWMDs;  // offset 0x1340
    GameCore::Cache::Player::Improvements m_kImprovements;  // offset 0x1360
    GameCore::Cache::Player::Stats m_kStats;  // offset 0x1380
    GameCore::Cache::Player::GreatPeoplePoints m_kGreatPeoplePoints;  // offset 0x1418
    GameCore::Cache::Player::Influence m_kInfluence;  // offset 0x1450
    GameCore::Cache::AI::Diplomatic m_kDiplomaticAI;  // offset 0x15c8
    GameCore::Cache::AI::GrandStrategic m_kGrandStrategicAI;  // offset 0x19d0
    GameCore::Cache::AI::InfluenceMap m_kInfluenceMap;  // offset 0x1a68
    GameCore::Cache::Player::Governors m_kGovernors;  // offset 0x1a88
};
}
#endif // XP2 scaffold
