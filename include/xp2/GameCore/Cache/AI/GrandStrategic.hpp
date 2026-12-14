#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::AI {

class GrandStrategic {
public:
    class Values;
    // XP2 declaration 0x2706410
    GrandStrategic(GameCore::Cache::Player::Instance * pkParent);
    // XP2 declaration 0x2706420
    ~GrandStrategic();
    // XP2 declaration 0x2706430
    void Initialize(const GameCore::AI::GrandStrategic * pkGrandStrategicAI, bool bInitializeChildObjects);
    // XP2 declaration 0x2706440
    void Update(const GameCore::AI::GrandStrategic * pkGrandStrategicAI, bool bUpdateChildObjects);
    // XP2 declaration 0x2706480
    void Initialize(const GameCore::AI::CultureAi * pkCultureAI, bool bInitializeChildObjects);
    // XP2 declaration 0x2706490
    void Update(const GameCore::AI::CultureAi * pkCultureAI, bool bUpdateChildObjects);
    // XP2 declaration 0x27064d0
    void Initialize(const GameCore::AI::Research * pkResearchAI, bool bInitializeChildObjects);
    // XP2 declaration 0x27064e0
    void Update(const GameCore::AI::Research * pkResearchAI, bool bUpdateChildObjects);
    // XP2 declaration 0x2706520
    void Uninitialize();
    // XP2 declaration 0x2706530
    // DWARF: static void Fill(const GameCore::AI::GrandStrategic * pkGrandStrategicAI, GameCore::Cache::AI::GrandStrategic::Values & kValues);
    static void Fill(const GameCore::AI::GrandStrategic * pkGrandStrategicAI, xp2::Type<"GameCore::Cache::AI::GrandStrategic::Values"> & kValues);
    // XP2 declaration 0x2706570
    // DWARF: static void Fill(const GameCore::AI::CultureAi * pkCultureAI, GameCore::Cache::AI::GrandStrategic::Values & kValues);
    static void Fill(const GameCore::AI::CultureAi * pkCultureAI, xp2::Type<"GameCore::Cache::AI::GrandStrategic::Values"> & kValues);
    // XP2 declaration 0x27065b0
    // DWARF: static void Fill(const GameCore::AI::Research * pkResearchAI, GameCore::Cache::AI::GrandStrategic::Values & kValues);
    static void Fill(const GameCore::AI::Research * pkResearchAI, xp2::Type<"GameCore::Cache::AI::GrandStrategic::Values"> & kValues);
    // XP2 declaration 0x27065f0
    void Update(const GameCore::Cache::PlayerDiplomacy::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x2706600
    void Update(const GameCore::Cache::AiGrandStrategic::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x276eed0
    // DWARF: const Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1, 0> > & GetRecommendedSettlingScores() const;
    const xp2::Type<"Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1, 0> >"> & GetRecommendedSettlingScores() const;
    // XP2 declaration 0x276eee0
    // DWARF: const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GetRecommendedSettlingSpots() const;
    const xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & GetRecommendedSettlingSpots() const;
    // XP2 declaration 0x276ef20
    // DWARF: const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GetRecommendedCivicScores() const;
    const xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & GetRecommendedCivicScores() const;
    // XP2 declaration 0x276ef30
    // DWARF: const Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & GetRecommendedCivics() const;
    const xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> & GetRecommendedCivics() const;
    // XP2 declaration 0x276ef40
    // DWARF: const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GetRecommendedTechScores() const;
    const xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & GetRecommendedTechScores() const;
    // XP2 declaration 0x276ef50
    // DWARF: const Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & GetRecommendedTechs() const;
    const xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> & GetRecommendedTechs() const;
private:
    GameCore::Cache::Player::Instance * m_pkParent;  // 0x0
    xp2::Type<"GameCore::Cache::AI::GrandStrategic::Values"> m_kValues;  // 0x8
};

class GrandStrategic::Values {
public:
    // XP2 declaration 0x2706610
    Values();
    // XP2 declaration 0x2706620
    ~Values();
    // XP2 declaration 0x2706630
    GrandStrategic::Values & operator=(const GrandStrategic::Values &);
    // XP2 declaration 0x27c7720
    Values(GrandStrategic::Values &&);
    // XP2 declaration 0x27c81d0
    Values(const GrandStrategic::Values &);
private:
    xp2::Type<"GameCore::AiGrandStrategic::Reflection::Variants1"> m_kVariants;  // 0x0
};

} // namespace xp2::GameCore::Cache::AI
