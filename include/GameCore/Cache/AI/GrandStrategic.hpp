#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AiGrandStrategic/Reflection/Variants1.hpp"

namespace GameCore::Cache::AI {

class GrandStrategic {
public:
    // Implicit special members.
    // Linux XP2 RVA 0x2706610 0x2706620 0x2706630 0x27c7720 0x27c81d0
    class Values {
    public:
        GameCore::AiGrandStrategic::Reflection::Variants1 m_kVariants;  // 0x0
    };

    GrandStrategic(GameCore::Cache::Player::Instance * pkParent);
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
    void Uninitialize();
    // XP2 declaration 0x2706530
    // DWARF: static void Fill(const GameCore::AI::GrandStrategic * pkGrandStrategicAI, GameCore::Cache::AI::GrandStrategic::Values & kValues);
    static void Fill(const GameCore::AI::GrandStrategic * pkGrandStrategicAI, Values & kValues);
    // XP2 declaration 0x2706570
    // DWARF: static void Fill(const GameCore::AI::CultureAi * pkCultureAI, GameCore::Cache::AI::GrandStrategic::Values & kValues);
    static void Fill(const GameCore::AI::CultureAi * pkCultureAI, Values & kValues);
    // XP2 declaration 0x27065b0
    // DWARF: static void Fill(const GameCore::AI::Research * pkResearchAI, GameCore::Cache::AI::GrandStrategic::Values & kValues);
    static void Fill(const GameCore::AI::Research * pkResearchAI, Values & kValues);
    void Update(const GameCore::Cache::PlayerDiplomacy::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    void Update(const GameCore::Cache::AiGrandStrategic::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // DWARF: const Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1, 0> > & GetRecommendedSettlingScores() const;
    const ::Types::Vector<GameCore::AI::SettleScoreInformation, ::Types::LinearAlloc::Default<1, 0>> & GetRecommendedSettlingScores() const;
    // DWARF: const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GetRecommendedSettlingSpots() const;
    const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> & GetRecommendedSettlingSpots() const;
    // DWARF: const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GetRecommendedCivicScores() const;
    const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> & GetRecommendedCivicScores() const;
    // DWARF: const Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & GetRecommendedCivics() const;
    const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>> & GetRecommendedCivics() const;
    // DWARF: const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GetRecommendedTechScores() const;
    const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> & GetRecommendedTechScores() const;
    // DWARF: const Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & GetRecommendedTechs() const;
    const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>> & GetRecommendedTechs() const;
private:
    GameCore::Cache::Player::Instance * m_pkParent;  // 0x0
    Values m_kValues;  // 0x8
};

} // namespace GameCore::Cache::AI
