#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::AI::CityBuild
namespace GameCore::Cache::AI {
class CityBuild {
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
private:
    struct Values;
public:
    // XP2 declaration 0x2705dc0
    static void Fill(const GameCore::AI::CityBuild * pkCityAi, GameCore::Cache::AI::CityBuild::Values & kValues);
    // XP2 declaration 0x276d640
    const Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & GetBuildUnits() const;
    // XP2 declaration 0x276d650
    const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GetBuilderIndices() const;
    // XP2 declaration 0x276d680
    const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GetRecommendedImprovementSpots() const;
    // XP2 declaration 0x276d670
    const Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & GetRecommendedImprovements() const;
    // XP2 declaration 0x276d660
    const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GetRecommendedImprovementScores() const;
    // XP2 declaration 0x276d6d0
    const Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & GetBuildRecommendations() const;
    // XP2 declaration 0x276d6c0
    const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GetBuildRecommendationScores() const;
protected:
    GameCore::Cache::City::Instance * m_pkParent;  // offset 0x0
    GameCore::Cache::AI::CityBuild::Values m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::AI::CityBuild::Values
namespace GameCore::Cache::AI {
struct CityBuild::Values {
public:
    // XP2 declaration 0x2705e70
    Values();
    // XP2 declaration 0x2705e80
    ~Values();
    // XP2 declaration 0x2705e90
    GameCore::Cache::AI::CityBuild::Values & operator=(const GameCore::Cache::AI::CityBuild::Values &);
    // XP2 declaration 0x27c7340
    Values(GameCore::Cache::AI::CityBuild::Values &&);
    // XP2 declaration 0x27c8400
    Values(const GameCore::Cache::AI::CityBuild::Values &);
    GameCore::AiCityBuild::Reflection::Variants1 m_kVariants;  // offset 0x0
};
}
#endif // XP2 scaffold
