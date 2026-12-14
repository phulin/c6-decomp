#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::AI {

class CityBuild {
public:
    class Values;
    // XP2 declaration 0x2705d70
    CityBuild(GameCore::Cache::City::Instance * pkParent);
    // XP2 declaration 0x2705d80
    ~CityBuild();
    // XP2 declaration 0x2705d90
    void Initialize(const GameCore::AI::CityBuild * pkCityAi, bool bInitializeChildObjects);
    // XP2 declaration 0x2705da0
    void Update(const GameCore::AI::CityBuild * pkCityAi, bool bUpdateChildObjects);
    // XP2 declaration 0x2705db0
    void Uninitialize();
    // XP2 declaration 0x2705dc0
    // DWARF: static void Fill(const GameCore::AI::CityBuild * pkCityAi, GameCore::Cache::AI::CityBuild::Values & kValues);
    static void Fill(const GameCore::AI::CityBuild * pkCityAi, xp2::Type<"GameCore::Cache::AI::CityBuild::Values"> & kValues);
    // XP2 declaration 0x2705e60
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x276d640
    // DWARF: const Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & GetBuildUnits() const;
    const xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> & GetBuildUnits() const;
    // XP2 declaration 0x276d650
    // DWARF: const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GetBuilderIndices() const;
    const xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & GetBuilderIndices() const;
    // XP2 declaration 0x276d660
    // DWARF: const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GetRecommendedImprovementScores() const;
    const xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & GetRecommendedImprovementScores() const;
    // XP2 declaration 0x276d670
    // DWARF: const Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & GetRecommendedImprovements() const;
    const xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> & GetRecommendedImprovements() const;
    // XP2 declaration 0x276d680
    // DWARF: const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GetRecommendedImprovementSpots() const;
    const xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & GetRecommendedImprovementSpots() const;
    // XP2 declaration 0x276d6c0
    // DWARF: const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GetBuildRecommendationScores() const;
    const xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & GetBuildRecommendationScores() const;
    // XP2 declaration 0x276d6d0
    // DWARF: const Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & GetBuildRecommendations() const;
    const xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> & GetBuildRecommendations() const;
private:
    GameCore::Cache::City::Instance * m_pkParent;  // 0x0
    xp2::Type<"GameCore::Cache::AI::CityBuild::Values"> m_kValues;  // 0x8
};

class CityBuild::Values {
public:
    // XP2 declaration 0x2705e70
    Values();
    // XP2 declaration 0x2705e80
    ~Values();
    // XP2 declaration 0x2705e90
    CityBuild::Values & operator=(const CityBuild::Values &);
    // XP2 declaration 0x27c7340
    Values(CityBuild::Values &&);
    // XP2 declaration 0x27c8400
    Values(const CityBuild::Values &);
private:
    xp2::Type<"GameCore::AiCityBuild::Reflection::Variants1"> m_kVariants;  // 0x0
};

} // namespace xp2::GameCore::Cache::AI
