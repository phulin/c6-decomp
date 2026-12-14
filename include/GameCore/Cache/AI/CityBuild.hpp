#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AiCityBuild/Reflection/Variants1.hpp"

namespace GameCore::Cache::AI {

class CityBuild {
public:
    // Implicit special members.
    // Linux XP2 RVA 0x2705e70 0x2705e80 0x2705e90 0x27c7340 0x27c8400
    class Values {
    public:
        GameCore::AiCityBuild::Reflection::Variants1 m_kVariants;  // 0x0
    };

    CityBuild(GameCore::Cache::City::Instance * pkParent);
    ~CityBuild();
    // XP2 declaration 0x2705d90
    void Initialize(const GameCore::AI::CityBuild * pkCityAi, bool bInitializeChildObjects);
    // XP2 declaration 0x2705da0
    void Update(const GameCore::AI::CityBuild * pkCityAi, bool bUpdateChildObjects);
    void Uninitialize();
    // XP2 declaration 0x2705dc0
    // DWARF: static void Fill(const GameCore::AI::CityBuild * pkCityAi, GameCore::Cache::AI::CityBuild::Values & kValues);
    static void Fill(const GameCore::AI::CityBuild * pkCityAi, Values & kValues);
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // DWARF: const Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & GetBuildUnits() const;
    const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>> & GetBuildUnits() const;
    // DWARF: const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GetBuilderIndices() const;
    const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> & GetBuilderIndices() const;
    // DWARF: const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GetRecommendedImprovementScores() const;
    const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> & GetRecommendedImprovementScores() const;
    // DWARF: const Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & GetRecommendedImprovements() const;
    const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>> & GetRecommendedImprovements() const;
    // DWARF: const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GetRecommendedImprovementSpots() const;
    const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> & GetRecommendedImprovementSpots() const;
    // DWARF: const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GetBuildRecommendationScores() const;
    const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> & GetBuildRecommendationScores() const;
    // DWARF: const Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & GetBuildRecommendations() const;
    const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>> & GetBuildRecommendations() const;
private:
    GameCore::Cache::City::Instance * m_pkParent;  // 0x0
    Values m_kValues;  // 0x8
};

} // namespace GameCore::Cache::AI
