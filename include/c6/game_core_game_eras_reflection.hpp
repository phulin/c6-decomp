#pragma once

#if 0 // XP2 scaffold
// GameCore::GameEras::Reflection::PlayerChoices1
namespace GameCore::GameEras::Reflection {
struct PlayerChoices1 {
public:
    // XP2 declaration 0x274c4a0
    PlayerChoices1();
    // XP2 declaration 0x274c510
    GameCore::GameEras::Reflection::PlayerChoices1 & operator=(const GameCore::GameEras::Reflection::PlayerChoices1 &);
    // XP2 declaration 0x274c550
    ~PlayerChoices1();
    eastl::vector<GameCore::CommemorationTypes, eastl::allocator> vCommemorateOptions;  // offset 0x0
    eastl::vector<int, eastl::allocator> vComplimentOptions;  // offset 0x20
    eastl::vector<GameCore::CommemorationTypes, eastl::allocator> vActiveCommemorations;  // offset 0x40
    int iNumAllowedCommemorations;  // offset 0x60
    // XP2 declaration 0x274c7a0
    bool operator==(const GameCore::GameEras::Reflection::PlayerChoices1 & rhs) const;
    // XP2 declaration 0x274c610
    bool operator!=(const GameCore::GameEras::Reflection::PlayerChoices1 & rhs) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameEras::Reflection::PlayerScores1
namespace GameCore::GameEras::Reflection {
struct PlayerScores1 {
public:
    // XP2 declaration 0x274c3f0
    PlayerScores1();
    // XP2 declaration 0x274c420
    GameCore::GameEras::Reflection::PlayerScores1 & operator=(const GameCore::GameEras::Reflection::PlayerScores1 &);
    // XP2 declaration 0x274c470
    ~PlayerScores1();
    eastl::vector<int, eastl::allocator> vEraScores;  // offset 0x0
    int iEraScorePerTechBoost;  // offset 0x20
    int iEraScorePerCivicBoost;  // offset 0x24
    int iEraScorePerCurrentTech;  // offset 0x28
    int iEraScorePerCurrentCivic;  // offset 0x2c
    int iEraScorePerCityReligionConversion;  // offset 0x30
    int iEraScorePerDistrictConstructed;  // offset 0x34
    int iEraScorePerCorpsKilled;  // offset 0x38
    int iEraScorePerArmyKilled;  // offset 0x3c
    int iEraScorePerTradeRouteCompleted;  // offset 0x40
    int iEraScorePerContinentDiscovered;  // offset 0x44
    int iEraScorePerNaturalWonderDiscovered;  // offset 0x48
    int iEraScorePerNonBarbarianUnitSeaKilled;  // offset 0x4c
    int iEraScorePerScienceBuildingConstructed;  // offset 0x50
    int iEraScorePerCultureBuildingConstructed;  // offset 0x54
    int iEraScorePerAerodromeBuildingConstructed;  // offset 0x58
    int iEraScorePerIndustrialBuildingConstructed;  // offset 0x5c
    int iEraScorePerSpySuccessfulMission;  // offset 0x60
    int iEraScorePerArtifactExtracted;  // offset 0x64
    int iEraScorePerGreatPersonEarned;  // offset 0x68
    int iEraScorePerNonBarbarianUnitKilledByGDR;  // offset 0x6c
    int iEraScorePerUnitPromotionEarned;  // offset 0x70
    // XP2 declaration 0x274c630
    bool operator==(const GameCore::GameEras::Reflection::PlayerScores1 & rhs) const;
    // XP2 declaration 0x274c600
    bool operator!=(const GameCore::GameEras::Reflection::PlayerScores1 & rhs) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameEras::Reflection::PlayerThresholds1
namespace GameCore::GameEras::Reflection {
struct PlayerThresholds1 {
public:
    // XP2 declaration 0x274c590
    PlayerThresholds1();
    // XP2 declaration 0x274c5c0
    GameCore::GameEras::Reflection::PlayerThresholds1 & operator=(const GameCore::GameEras::Reflection::PlayerThresholds1 &);
    // XP2 declaration 0x274c5f0
    ~PlayerThresholds1();
    int iGoldenAgeThreshold;  // offset 0x0
    int iDarkAgeThreshold;  // offset 0x4
    int iGoldenAgeBaseThreshold;  // offset 0x8
    int iDarkAgeBaseThreshold;  // offset 0xc
    int iBaseline;  // offset 0x10
    eastl::vector<int, eastl::allocator> vThresholdShifts;  // offset 0x18
    // XP2 declaration 0x274c940
    bool operator==(const GameCore::GameEras::Reflection::PlayerThresholds1 & rhs) const;
    // XP2 declaration 0x274c620
    bool operator!=(const GameCore::GameEras::Reflection::PlayerThresholds1 & rhs) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameEras::Reflection::Variants1
namespace GameCore::GameEras::Reflection {
struct Variants1 {
public:
    // XP2 declaration 0x274c9f0
    Variants1();
    // XP2 declaration 0x274cc90
    ~Variants1();
    // XP2 declaration 0x274cce0
    GameCore::GameEras::Reflection::Variants1 & operator=(const GameCore::GameEras::Reflection::Variants1 &);
    GameCore::EraTypes m_eCurrentEra;  // offset 0x0
    GameCore::EraTypes m_eFinalEra;  // offset 0x4
    int m_iCurrentEraStartTurn;  // offset 0x8
    int m_iCurrentEraMinimumEndTurn;  // offset 0xc
    int m_iCurrentEraMaximumEndTurn;  // offset 0x10
    int m_iCurrentEraNumPlayersMoreAdvanced;  // offset 0x14
    int m_iCurrentEraNumPlayersAsOrLessAdvanced;  // offset 0x18
    int m_iNextEraCountdown;  // offset 0x1c
    Types::StaticArray<bool, 64> m_abCurrentGoldenAges;  // offset 0x20
    Types::StaticArray<bool, 64> m_abCurrentHeroicGoldenAges;  // offset 0x60
    Types::StaticArray<bool, 64> m_abCurrentDarkAges;  // offset 0xa0
    Types::StaticArray<bool, 64> m_abAlwaysAllowCommemorationQuest;  // offset 0xe0
    Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64> m_akCurrentPlayerScores;  // offset 0x120
    Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64> m_akPreviousPlayerScores;  // offset 0x1f20
    Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64> m_akPreviousPreviousPlayerScores;  // offset 0x3d20
    Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64> m_akCurrentPlayerChoices;  // offset 0x5b20
    Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64> m_akCurrentPlayerThresholds;  // offset 0x7520
    Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64> m_akPreviousPlayerThresholds;  // offset 0x8320
    // XP2 declaration 0x274bc90
    bool operator==(const GameCore::GameEras::Reflection::Variants1 & rhs) const;
};
}
#endif // XP2 scaffold
