#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::CollectionIndexData
namespace GameCore::AI {
struct CollectionIndexData {
public:
    bool FoundItem;  // offset 0x0
    int IteratorIndex;  // offset 0x4
    int IteratorIndex2;  // offset 0x8
    int IteratorIndex3;  // offset 0xc
    // XP2 declaration 0x20e8bd0
    CollectionIndexData();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GameEffectAnalysis::AnalysisData
namespace GameCore::AI {
struct GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df110
    AnalysisData();
    // XP2 declaration 0x20e0c40
    // XP2 declaration 0x20e2340
    virtual ~AnalysisData();  // virtual slot 0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GameEffectAnalyzer
namespace GameCore::AI {
class GameEffectAnalyzer {
public:
    // XP2 declaration 0x20e4650
    GameEffectAnalyzer();
    // XP2 declaration 0x20e7c20
    ~GameEffectAnalyzer();
    // XP2 declaration 0x20e7d60
    bool InitializeModifierAnalysis(const GameEffects::ModifierDefinitionReference & mod, GameCore::AI::ModifierAnalyzer & analyzer);
    // XP2 declaration 0x20e7f70
    static bool AnalyzeModifier(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::ModifierAnalyzer & analyzer, GameCore::AI::AiMapChanges & changes);
private:
    std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis *, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<const unsigned int, GameCore::AI::GameEffectAnalysis *> > > m_effectAnalyzers;  // offset 0x0
    std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis *, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<const unsigned int, GameCore::AI::GameCollectionAnalysis *> > > m_collectionAnalyzers;  // offset 0x48
    std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis *, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<const unsigned int, GameCore::AI::GameRequirementAnalysis *> > > m_requirementAnalyzers;  // offset 0x90
    std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementSetAnalyzer, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<const unsigned int, GameCore::AI::GameRequirementSetAnalyzer> > > m_requirementSetAnalyzers;  // offset 0xd8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GameModifierAnalysis
namespace GameCore::AI {
struct GameModifierAnalysis {
public:
    // XP2 declaration 0x1fccec0
    ~GameModifierAnalysis();
    // XP2 declaration 0x1fcd340
    GameCore::AI::GameModifierAnalysis & operator=(const GameCore::AI::GameModifierAnalysis &);
    // XP2 declaration 0x20dd370
    GameModifierAnalysis(const GameCore::AI::GameModifierAnalysis &);
    // XP2 declaration 0x26c0880
    GameCore::AI::GameModifierAnalysis & operator=(GameCore::AI::GameModifierAnalysis &&);
    GameCore::BeliefTypes Belief;  // offset 0x0
    GameCore::BuildingTypes Building;  // offset 0x4
    int Count;  // offset 0x8
    GameCore::Player::ComponentID CityId;  // offset 0x10
    GameCore::CivicTypes Civic;  // offset 0x18
    GameCore::DistrictTypes District;  // offset 0x1c
    GameCore::FeatureTypes Feature;  // offset 0x20
    GameCore::GovernorTypes Governor;  // offset 0x24
    GameCore::GovernmentTypes Government;  // offset 0x28
    GameCore::GovernmentSlotTypes GovernmentSlot;  // offset 0x2c
    GameCore::GreatWorkObjectTypes GreatWorkObject;  // offset 0x30
    GameCore::HandicapTypes Handicap;  // offset 0x34
    GameCore::ImprovementTypes Improvement;  // offset 0x38
    GameCore::MinorCivBonusTypes MinorCivType;  // offset 0x3c
    GameCore::PlayerTypes Opponent;  // offset 0x40
    GameCore::PolicyTypes Policy;  // offset 0x44
    GameCore::ReligionTypes Religion;  // offset 0x48
    GameCore::ResourceTypes Resource;  // offset 0x4c
    GameCore::TechTypes Technology;  // offset 0x50
    GameCore::UnitOperationTypes UnitOperation;  // offset 0x54
    GameCore::UnitPromotionClassTypes UnitPromotionClass;  // offset 0x58
    GameCore::UnitTypes Unit1;  // offset 0x5c
    GameCore::UnitTypes Unit2;  // offset 0x60
    GameCore::YieldTypes Yield;  // offset 0x64
    GameCore::ProjectTypes Project;  // offset 0x68
    GameCore::GreatPersonClassTypes GreatPersonClass;  // offset 0x6c
    const GameCore::City::Instance * City;  // offset 0x70
    const GameCore::District::Instance * DistrictInstance;  // offset 0x78
    const GameCore::Player::Instance * Player;  // offset 0x80
    const GameCore::Map::Plot::Instance * Plot;  // offset 0x88
    const GameCore::Unit::Instance * Unit;  // offset 0x90
    Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > UnitList;  // offset 0x98
    bool BestImprovement;  // offset 0xb0
    int StartTurn;  // offset 0xb4
    int TimeHorizon;  // offset 0xb8
    float DiscountRate;  // offset 0xbc
    int ExpectedBonusValue;  // offset 0xc0
    int ExpectedTurnsToMeet;  // offset 0xc4
    int AnalysisDepth;  // offset 0xc8
    GameCore::AI::CollectionIndexData CollectionIndex;  // offset 0xcc
    // XP2 declaration 0x20e7cc0
    GameModifierAnalysis();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GameRequirementAnalysis::AnalysisData
namespace GameCore::AI {
struct GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f38b0
    AnalysisData();
    // XP2 declaration 0x20f38e0
    // XP2 declaration 0x20f39b0
    virtual ~AnalysisData();  // virtual slot 0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GameRequirementSetAnalyzer
namespace GameCore::AI {
class GameRequirementSetAnalyzer {
private:
    enum class TestType : int { ALL = 0, ANY = 1, NONE = 2, };
public:
    // No separate body
    GameRequirementSetAnalyzer();
    // XP2 declaration 0x20e4080
    GameRequirementSetAnalyzer(GameEffects::RequirementSetDefinitionReference & definition, std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis *, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<const unsigned int, GameCore::AI::GameRequirementAnalysis *> > > & analyzers);
    // XP2 declaration 0x20e43e0
    GameRequirementSetAnalyzer(const GameCore::AI::GameRequirementSetAnalyzer & rhs);
    // XP2 declaration 0x20e4430
    GameCore::AI::GameRequirementSetAnalyzer & operator=(const GameCore::AI::GameRequirementSetAnalyzer & rhs);
    // XP2 declaration 0x20e44c0
    GameRequirementSetAnalyzer(GameCore::AI::GameRequirementSetAnalyzer && rhs);
    // XP2 declaration 0x20e4510
    GameCore::AI::GameRequirementSetAnalyzer & operator=(GameCore::AI::GameRequirementSetAnalyzer && rhs);
    // XP2 declaration 0x20e4530
    ~GameRequirementSetAnalyzer();
    // XP2 declaration 0x20e4590
    bool MeetsRequirements(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::AiMapChanges & changes) const;
private:
    struct RequirementInfo;
    GameCore::AI::GameRequirementSetAnalyzer::TestType m_setType;  // offset 0x0
    Types::Vector<GameCore::AI::GameRequirementSetAnalyzer::RequirementInfo, Types::LinearAlloc::Default<1, 0> > m_requirements;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GameRequirementSetAnalyzer::RequirementInfo
namespace GameCore::AI {
struct GameRequirementSetAnalyzer::RequirementInfo {
public:
    GameCore::AI::GameRequirementAnalysis * Requirement;  // offset 0x0
    GameCore::AI::GameRequirementAnalysis::DataPtr Data;  // offset 0x8
    bool InvertResult;  // offset 0x10
    // XP2 declaration 0x20eb0a0
    RequirementInfo();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::ModifierAnalyzer
namespace GameCore::AI {
struct ModifierAnalyzer {
public:
    // XP2 declaration 0x2052df0
    ModifierAnalyzer(const GameCore::AI::ModifierAnalyzer &);
    // XP2 declaration 0x20e7c70
    ModifierAnalyzer();
    // XP2 declaration 0x20e7c90
    ~ModifierAnalyzer();
    GameCore::AI::GameEffectAnalysis * EffectAnalyzer;  // offset 0x0
    GameCore::AI::GameCollectionAnalysis * CollectionAnalyzer;  // offset 0x8
    uint SubjectRequirementHash;  // offset 0x10
    GameEffects::ModifierId ModifierId;  // offset 0x18
    GameCore::AI::GameEffectAnalysis::AnalysisData * EffectAnalyzerData;  // offset 0x30
};
}
#endif // XP2 scaffold
