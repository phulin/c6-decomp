#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI { class CityBuild; }
namespace GameCore::Cache::City::EventStream { class Entry; }
namespace GameCore::Cache::City { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_AiCityBuild_Reflection.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::AI {

class CityBuild {
public:
    struct Values;
    struct Values {
        GameCore::AiCityBuild::Reflection::Variants1 m_kVariants;
    };
protected:
    GameCore::Cache::City::Instance * m_pkParent;
    GameCore::Cache::AI::CityBuild::Values m_kValues;
public:
    // XP2 declaration 0x2705d70
    CityBuild(GameCore::Cache::City::Instance * pkParent);
    // XP2 declaration 0x2705d80
    ~CityBuild();
    // XP2 declaration 0x2705d90
    void Initialize(const GameCore::AI::CityBuild * pkCityAi, bool bInitializeChildObjects);
    // XP2 declaration 0x2705db0
    void Uninitialize();
    // XP2 declaration 0x2705da0
    void Update(const GameCore::AI::CityBuild * pkCityAi, bool bUpdateChildObjects);
    // XP2 declaration 0x2705e60
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x2705dc0
    static void Fill(const GameCore::AI::CityBuild * pkCityAi, GameCore::Cache::AI::CityBuild::Values & kValues);
    // XP2 declaration 0x276d640
    const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & GetBuildUnits() const;
    // XP2 declaration 0x276d650
    const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GetBuilderIndices() const;
    // XP2 declaration 0x276d680
    const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GetRecommendedImprovementSpots() const;
    // XP2 declaration 0x276d670
    const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & GetRecommendedImprovements() const;
    // XP2 declaration 0x276d660
    const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GetRecommendedImprovementScores() const;
    // XP2 declaration 0x276d6d0
    const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & GetBuildRecommendations() const;
    // XP2 declaration 0x276d6c0
    const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GetBuildRecommendationScores() const;
};

} // namespace GameCore::Cache::AI

#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
namespace GameCore::Cache::AI {
inline const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & CityBuild::GetBuildUnits() const {
    return m_kValues.m_kVariants.BuildUnitHashes;
}
}
namespace GameCore::Cache::AI {
inline const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & CityBuild::GetBuilderIndices() const {
    return m_kValues.m_kVariants.BuilderStartingIndices;
}
}
namespace GameCore::Cache::AI {
inline const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & CityBuild::GetRecommendedImprovementScores() const {
    return m_kValues.m_kVariants.BestImprovementScores;
}
}
namespace GameCore::Cache::AI {
inline const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & CityBuild::GetRecommendedImprovements() const {
    return m_kValues.m_kVariants.BestImprovementHashes;
}
}
namespace GameCore::Cache::AI {
inline const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & CityBuild::GetRecommendedImprovementSpots() const {
    return m_kValues.m_kVariants.BestImprovementSpots;
}
}
namespace GameCore::Cache::AI {
inline const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & CityBuild::GetBuildRecommendationScores() const {
    return m_kValues.m_kVariants.BuildRecommendationScores;
}
}
namespace GameCore::Cache::AI {
inline const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & CityBuild::GetBuildRecommendations() const {
    return m_kValues.m_kVariants.BuildRecommendationHashes;
}
}
