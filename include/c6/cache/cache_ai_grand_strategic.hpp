#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::AI::GrandStrategic
namespace GameCore::Cache::AI {
class GrandStrategic {
public:
    // XP2 declaration 0x2706410
    GrandStrategic(GameCore::Cache::Player::Instance * pkParent);
    // XP2 declaration 0x2706420
    ~GrandStrategic();
    // XP2 declaration 0x2706430
    void Initialize(const GameCore::AI::GrandStrategic * pkGrandStrategicAI, bool bInitializeChildObjects);
    // XP2 declaration 0x2706480
    void Initialize(const GameCore::AI::CultureAi * pkCultureAI, bool bInitializeChildObjects);
    // XP2 declaration 0x27064d0
    void Initialize(const GameCore::AI::Research * pkResearchAI, bool bInitializeChildObjects);
    // XP2 declaration 0x2706520
    void Uninitialize();
    // XP2 declaration 0x2706440
    void Update(const GameCore::AI::GrandStrategic * pkGrandStrategicAI, bool bUpdateChildObjects);
    // XP2 declaration 0x2706490
    void Update(const GameCore::AI::CultureAi * pkCultureAI, bool bUpdateChildObjects);
    // XP2 declaration 0x27064e0
    void Update(const GameCore::AI::Research * pkResearchAI, bool bUpdateChildObjects);
    // XP2 declaration 0x2706600
    void Update(const GameCore::Cache::AiGrandStrategic::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27065f0
    void Update(const GameCore::Cache::PlayerDiplomacy::EventStream::Entry & kEventData, bool bUpdateChildObjects);
private:
    struct Values;
public:
    // XP2 declaration 0x2706530
    static void Fill(const GameCore::AI::GrandStrategic * pkGrandStrategicAI, GameCore::Cache::AI::GrandStrategic::Values & kValues);
    // XP2 declaration 0x2706570
    static void Fill(const GameCore::AI::CultureAi * pkCultureAI, GameCore::Cache::AI::GrandStrategic::Values & kValues);
    // XP2 declaration 0x27065b0
    static void Fill(const GameCore::AI::Research * pkResearchAI, GameCore::Cache::AI::GrandStrategic::Values & kValues);
    // XP2 declaration 0x276eee0
    const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GetRecommendedSettlingSpots() const;
    // XP2 declaration 0x276eed0
    const Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1, 0> > & GetRecommendedSettlingScores() const;
    // XP2 declaration 0x276ef50
    const Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & GetRecommendedTechs() const;
    // XP2 declaration 0x276ef40
    const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GetRecommendedTechScores() const;
    // XP2 declaration 0x276ef30
    const Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & GetRecommendedCivics() const;
    // XP2 declaration 0x276ef20
    const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GetRecommendedCivicScores() const;
protected:
    GameCore::Cache::Player::Instance * m_pkParent;  // offset 0x0
    GameCore::Cache::AI::GrandStrategic::Values m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::AI::GrandStrategic::Values
namespace GameCore::Cache::AI {
struct GrandStrategic::Values {
public:
    // XP2 declaration 0x2706610
    Values();
    // XP2 declaration 0x2706620
    ~Values();
    // XP2 declaration 0x2706630
    GameCore::Cache::AI::GrandStrategic::Values & operator=(const GameCore::Cache::AI::GrandStrategic::Values &);
    // XP2 declaration 0x27c7720
    Values(GameCore::Cache::AI::GrandStrategic::Values &&);
    // XP2 declaration 0x27c81d0
    Values(const GameCore::Cache::AI::GrandStrategic::Values &);
    GameCore::AiGrandStrategic::Reflection::Variants1 m_kVariants;  // offset 0x0
};
}
#endif // XP2 scaffold
