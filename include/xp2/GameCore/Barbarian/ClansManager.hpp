#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Barbarian {

class ClansManager {
public:
    // XP2 declaration 0x2636e20
    ClansManager();
private:
    // XP2 declaration 0x26376a0
    void InitializeLogging();
    // XP2 declaration 0x2638560
    void LogStats();
public:
    // XP2 declaration 0x2638c40
    GameCore::BarbarianTribeTypes SelectTribeTypeForPlot(GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x2638d60
    int GetTribePriorityForPlot(GameCore::BarbarianTribeTypes eTribeType, GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x2638ec0
    static bool TestBarbarianTribeMapCondition(GameCore::Definition::BarbarianTribe_MapConditionSet * pkSetInfo, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x263a260
    GameCore::TechTypes GetBestTechStealForTribe(GameCore::Barbarian::Instance * pkTribe) const;
private:
    // XP2 declaration 0x263b140
    void OnTribeStoleTech(GameCore::Barbarian::Instance * pkTribe, GameCore::TechTypes eTech);
    // XP2 declaration 0x263b250
    void OnTribeClaimedUniqueUnit(GameCore::Barbarian::Instance * pkTribe, GameCore::UnitTypes eUnit);
    // XP2 declaration 0x263b360
    void OnTribeConvertedToCiv(GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x263c460
    void OnGameTurnEnded(unsigned int uiCurrentTurn);
public:
    // XP2 declaration 0x263c5c0
    void LogEvent(int iTribeIndex, String::Basic sEvent);
    // XP2 declaration 0x263c7a0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x283b040
    ~ClansManager();
    // XP2 declaration 0x283b160
    GameCore::Barbarian::ClansManager & operator=(GameCore::Barbarian::ClansManager &&);
private:
    xp2::Type<"const int"> BARBARIAN_CLANSMANAGER_LOGGING_CLANSTATS;
    xp2::Type<"const int"> BARBARIAN_CLANSMANAGER_LOGGING_PLAYERSTATS;
    xp2::Type<"const int"> BARBARIAN_CLANSMANAGER_LOGGING_EVENTS;
    xp2::Type<"GameCore::Message::Handle"> m_kOnTribeCreated;  // 0x8
    xp2::Type<"GameCore::Message::Handle"> m_kOnTribeDestroyed;  // 0x18
    xp2::Type<"GameCore::Message::Handle"> m_kOnTribeStoleTech;  // 0x28
    xp2::Type<"GameCore::Message::Handle"> m_kOnTribeClaimedUniqueUnit;  // 0x38
    xp2::Type<"GameCore::Message::Handle"> m_kOnTribeConvertedToCiv;  // 0x48
    xp2::Type<"GameCore::Message::Handle"> m_kOnTribeRaided;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_kOnTribeHired;  // 0x68
    xp2::Type<"GameCore::Message::Handle"> m_kOnTribeBribed;  // 0x78
    xp2::Type<"GameCore::Message::Handle"> m_kOnTribeBribeExpired;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_kOnTribeRansomed;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_kOnTribeIncited;  // 0xa8
    xp2::Type<"GameCore::Message::Handle"> m_kOnCityBuilt;  // 0xb8
    xp2::Type<"GameCore::Message::Handle"> m_kOnGameTurnEnded;  // 0xc8
    xp2::Type<"GameCore::ParentPtr<GameCore::Barbarian::Manager>"> m_pBarbarianManager;  // 0xd8
    GameCore::Barbarian::UniqueUnitClaimList m_aUniqueUnitClaims;  // 0xe0
    int m_iUniqueUnitClaimCounter;  // 0x100
    int m_iConversionPointThreshold;  // 0x104
};

} // namespace xp2::GameCore::Barbarian
