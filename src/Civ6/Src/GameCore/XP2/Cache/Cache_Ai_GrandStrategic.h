#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI { class CultureAi; }
namespace GameCore::AI { class GrandStrategic; }
namespace GameCore::AI { class Research; }
namespace GameCore::AI { struct SettleScoreInformation; }
namespace GameCore::Cache::AiGrandStrategic::EventStream { class Entry; }
namespace GameCore::Cache::Player { class Instance; }
namespace GameCore::Cache::PlayerDiplomacy::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_AiGrandStrategic_Reflection.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::AI {

class GrandStrategic {
public:
    struct Values;
    struct Values {
        GameCore::AiGrandStrategic::Reflection::Variants1 m_kVariants;
    };
protected:
    GameCore::Cache::Player::Instance * m_pkParent;
    GameCore::Cache::AI::GrandStrategic::Values m_kValues;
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
    // XP2 declaration 0x2706530
    static void Fill(const GameCore::AI::GrandStrategic * pkGrandStrategicAI, GameCore::Cache::AI::GrandStrategic::Values & kValues);
    // XP2 declaration 0x2706570
    static void Fill(const GameCore::AI::CultureAi * pkCultureAI, GameCore::Cache::AI::GrandStrategic::Values & kValues);
    // XP2 declaration 0x27065b0
    static void Fill(const GameCore::AI::Research * pkResearchAI, GameCore::Cache::AI::GrandStrategic::Values & kValues);
    // XP2 declaration 0x276eee0
    const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GetRecommendedSettlingSpots() const;
    // XP2 declaration 0x276eed0
    const ::Types::Vector<GameCore::AI::SettleScoreInformation, ::Types::LinearAlloc::Default<1, 0> > & GetRecommendedSettlingScores() const;
    // XP2 declaration 0x276ef50
    const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & GetRecommendedTechs() const;
    // XP2 declaration 0x276ef40
    const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GetRecommendedTechScores() const;
    // XP2 declaration 0x276ef30
    const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & GetRecommendedCivics() const;
    // XP2 declaration 0x276ef20
    const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GetRecommendedCivicScores() const;
};

} // namespace GameCore::Cache::AI

#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
namespace GameCore::Cache::AI {
inline const ::Types::Vector<GameCore::AI::SettleScoreInformation, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::GetRecommendedSettlingScores() const {
    return m_kValues.m_kVariants.BestSettlingScores;
}
}
namespace GameCore::Cache::AI {
inline const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::GetRecommendedSettlingSpots() const {
    return m_kValues.m_kVariants.BestSettlingSpots;
}
}
namespace GameCore::Cache::AI {
inline const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::GetRecommendedCivicScores() const {
    return m_kValues.m_kVariants.BestCivicsScores;
}
}
namespace GameCore::Cache::AI {
inline const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::GetRecommendedCivics() const {
    return m_kValues.m_kVariants.BestCivicsToResearch;
}
}
namespace GameCore::Cache::AI {
inline const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::GetRecommendedTechScores() const {
    return m_kValues.m_kVariants.BestTechScores;
}
}
namespace GameCore::Cache::AI {
inline const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::GetRecommendedTechs() const {
    return m_kValues.m_kVariants.BestTechsToResearch;
}
}
