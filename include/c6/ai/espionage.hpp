#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::Espionage
namespace GameCore::AI {
class Espionage {
public:
    // XP2 declaration 0x20b1410
    Espionage();
    // XP2 declaration 0x20b1b30
    ~Espionage();
    // XP2 declaration 0x20b1c40
    bool Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x20b1d00
    void Uninitialize();
    // XP2 declaration 0x20b1dc0
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x20b1dd0
    GameCore::AI::EspionageAct GetBestOpFor(GameCore::Player::CityID city, const GameCore::Unit::Instance * spy) const;
    // XP2 declaration 0x20b2040
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x20b2a90
    void NoteCapturedSpy(const GameCore::Player::CityID & cityId, GameCore::PlayerTypes player);
    // XP2 declaration 0x20b2bd0
    GameCore::UnitOperationTypes GetMostUsedSpyMission() const;
    // XP2 declaration 0x20b1ad0
    static GameCore::UnitOperationTypes GetUnitOperationType(GameCore::AI::EspionageAct act);
    // XP2 declaration 0x20b13b0
    static GameCore::UnitOperationTypes GetUnitOperationOperationType(GameCore::AI::EspionageAct act);
    // XP2 declaration 0x20b9ef0
    FAutoArchive & GetAutoArchive();
    static const uint AI_ESPIONAGE_LOGGING = 537919888;
private:
    // XP2 declaration 0x20aff30
    void InitArchive();
    // XP2 declaration 0x20af990
    void InitializeSignals();
    // XP2 declaration 0x20b2c70
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x20b2ef0
    void OnSpyMissionCompleted(GameCore::AI::EspionageAct spyMission, GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected);
    FAutoArchiveClassContainer<GameCore::AI::Espionage> m_syncArchive;  // offset 0x0
    bool m_Initialized;  // offset 0x98
    GameCore::Player::Instance * m_player;  // offset 0xa0
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Espionage> m_priority;  // offset 0xa8
    FAutoVariable<Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Espionage> m_analyses;  // offset 0xc0
    GameCore::AI::EspionageAnalyzer m_analyzer;  // offset 0xe8
    FAutoVariable<Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Espionage> m_citySpyMemoryCityId;  // offset 0x120
    FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Espionage> m_citySpyMemoryCaptures;  // offset 0x148
    FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Espionage> m_citySpyMemoryTurn;  // offset 0x170
    FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Espionage> m_spyMissionsAgainstMe;  // offset 0x198
    GameCore::Message::Handle m_startTurnSignal;  // offset 0x1c0
    GameCore::Message::Handle m_turnActivatedSignal;  // offset 0x1d0
    GameCore::Message::Handle m_offTurnSignal;  // offset 0x1e0
    GameCore::Message::Handle m_onSpyDisruptRocketry;  // offset 0x1f0
    GameCore::Message::Handle m_onSpyGreatWorkHeist;  // offset 0x200
    GameCore::Message::Handle m_onSpyRecruitPartisans;  // offset 0x210
    GameCore::Message::Handle m_onSpySabotageProduction;  // offset 0x220
    GameCore::Message::Handle m_onSpySiphonFunds;  // offset 0x230
    GameCore::Message::Handle m_onSpyStealTechBoost;  // offset 0x240
    GameCore::Message::Handle m_onSpyFabricateScandal;  // offset 0x250
    GameCore::Message::Handle m_onSpyFomentUnrest;  // offset 0x260
    GameCore::Message::Handle m_onSpyNeutralizeGovernor;  // offset 0x270
    GameCore::Message::Handle m_onSpyBreachDam;  // offset 0x280
    FAutoVariable<bool, GameCore::AI::Espionage> m_doneOffTurn;  // offset 0x290
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::EspionageAnalyzer
namespace GameCore::AI {
class EspionageAnalyzer : public Platform::Job {
public:
    // XP2 declaration 0x20b4700
    virtual ~EspionageAnalyzer();  // virtual slot 0
    // XP2 declaration 0x20b0140
    EspionageAnalyzer();
    // XP2 declaration 0x20b0170
    void Initialize(Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers, GameCore::PlayerTypes playerId);
    // XP2 declaration 0x20b0180
    virtual void Execute(const uint32 nThreadID);  // virtual slot 2
    // No separate body
    void ResetTurn();
    // No separate body
    bool IsUpdated() const;
private:
    Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1, 0> > * m_analyzers;  // offset 0x28
    GameCore::PlayerTypes m_playerId;  // offset 0x30
    bool m_isUpdated;  // offset 0x34
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::EspionageCityAnalysis
namespace GameCore::AI {
class EspionageCityAnalysis {
public:
    // XP2 declaration 0x20b6680
    EspionageCityAnalysis(GameCore::AI::EspionageCityAnalysis &&);
    // XP2 declaration 0x20b00a0
    EspionageCityAnalysis();
    // XP2 declaration 0x20b00e0
    void Initialize(GameCore::Player::CityID cityId, int numCaptures);
    // XP2 declaration 0x20b3da0
    const GameCore::Player::CityID & GetCity() const;
    // XP2 declaration 0x20b42a0
    GameCore::FixedPoint GetBaseScoreFor(GameCore::AI::EspionageAct action) const;
    // XP2 declaration 0x20afff0
    AutoVariableString toString() const;
private:
    using iterator = GameCore::FixedPoint *;
    using const_iterator = const GameCore::FixedPoint *;
public:
    // No separate body
    GameCore::AI::EspionageCityAnalysis::iterator begin();
    // XP2 declaration 0x20b42d0
    GameCore::AI::EspionageCityAnalysis::const_iterator begin() const;
    // No separate body
    GameCore::AI::EspionageCityAnalysis::iterator end();
    // XP2 declaration 0x20b42e0
    GameCore::AI::EspionageCityAnalysis::const_iterator end() const;
    // No separate body
    uint size() const;
private:
    GameCore::Player::CityID m_cityId;  // offset 0x0
    GameCore::AI::EspionageActionList<GameCore::FixedPoint> m_actionValues;  // offset 0x8
    int m_numCaptures;  // offset 0x34
};
}
#endif // XP2 scaffold
