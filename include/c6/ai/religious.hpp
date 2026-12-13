#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::BeliefAnalysis
namespace GameCore::AI {
class BeliefAnalysis {
public:
    // XP2 declaration 0x2179550
    ~BeliefAnalysis();
    // XP2 declaration 0x2172130
    BeliefAnalysis();
    // No separate body
    BeliefAnalysis(const GameCore::AI::BeliefAnalysis &);
    // XP2 declaration 0x2172170
    BeliefAnalysis(GameCore::AI::BeliefAnalysis && rhs);
    // XP2 declaration 0x217a9e0
    GameCore::AI::BeliefAnalysis & operator=(const GameCore::AI::BeliefAnalysis & rhs);
    // No separate body
    GameCore::AI::BeliefAnalysis & operator=(GameCore::AI::BeliefAnalysis &&);
    // XP2 declaration 0x2171790
    void Initialize(GameCore::BeliefTypes belief, const GameCore::Player::Instance * player);
    // XP2 declaration 0x2172270
    void Execute(const uint32 threadId);
    // XP2 declaration 0x2179f00
    GameCore::BeliefTypes GetBelief() const;
    // XP2 declaration 0x217a5b0
    GameCore::BeliefClassTypes GetBeliefClass() const;
    // XP2 declaration 0x2179f20
    GameCore::FixedPoint GetBonus() const;
    // XP2 declaration 0x2179f10
    bool IsTaken() const;
    // XP2 declaration 0x2171f70
    AutoVariableString toString() const;
private:
    const GameCore::Player::Instance * m_player;  // offset 0x0
    GameCore::BeliefTypes m_belief;  // offset 0x8
    GameCore::BeliefClassTypes m_beliefClass;  // offset 0xc
    bool m_isTaken;  // offset 0x10
    GameCore::FixedPoint m_expectedBonusValue;  // offset 0x14
    Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> > m_modAnalyzers;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BeliefAnalysisJob
namespace GameCore::AI {
class BeliefAnalysisJob : public Platform::Job {
public:
    // XP2 declaration 0x217a5d0
    virtual ~BeliefAnalysisJob();  // virtual slot 0
    // XP2 declaration 0x21723e0
    BeliefAnalysisJob();
    // XP2 declaration 0x2172410
    void Initialize(Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1, 0> > & evaluations);
    // XP2 declaration 0x2172420
    virtual void Execute(const uint32 threadId);  // virtual slot 2
    // XP2 declaration 0x21813e0
    void ResetTurn();
    // No separate body
    bool IsUpdated() const;
private:
    Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1, 0> > * m_evaluations;  // offset 0x28
    bool m_isUpdated;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityReligionAnalysis
namespace GameCore::AI {
struct CityReligionAnalysis {
public:
    // XP2 declaration 0x217a2b0
    CityReligionAnalysis();
    // XP2 declaration 0x217a410
    ~CityReligionAnalysis();
    // XP2 declaration 0x217ae50
    CityReligionAnalysis(const GameCore::AI::CityReligionAnalysis &);
    // XP2 declaration 0x217af50
    CityReligionAnalysis(GameCore::AI::CityReligionAnalysis &&);
    GameCore::Player::CityID CityId;  // offset 0x0
    GameCore::PlotCoord Location;  // offset 0x8
    GameCore::PlotCoord ReachableLocation;  // offset 0x10
    GameCore::FixedPoint ConversionScore;  // offset 0x18
    GameCore::FixedPoint StrengthNeededForMajority;  // offset 0x1c
    bool AlreadyConverted;  // offset 0x20
    GameCore::FixedPoint CommittedConversionScore;  // offset 0x24
    Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > AssignedUnits;  // offset 0x28
    // XP2 declaration 0x2172040
    AutoVariableString toString() const;
};
}
#endif // XP2 scaffold
