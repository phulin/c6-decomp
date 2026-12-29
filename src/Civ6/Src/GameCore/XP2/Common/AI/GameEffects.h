#pragma once

#include <functional>
#include <memory>
#include <utility>

namespace GameCore::AI {

struct CollectionIndexData {
    bool FoundItem;
    int IteratorIndex;
    int IteratorIndex2;
    int IteratorIndex3;
    // XP2 declaration 0x20e8bd0
    CollectionIndexData();
};

} // namespace GameCore::AI

namespace GameCore::City { class Instance; }
namespace GameCore::District { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI {

struct GameModifierAnalysis {
    GameCore::BeliefTypes Belief;
    GameCore::BuildingTypes Building;
    int Count;
    GameCore::Player::ComponentID CityId;
    GameCore::CivicTypes Civic;
    GameCore::DistrictTypes District;
    GameCore::FeatureTypes Feature;
    GameCore::GovernorTypes Governor;
    GameCore::GovernmentTypes Government;
    GameCore::GovernmentSlotTypes GovernmentSlot;
    GameCore::GreatWorkObjectTypes GreatWorkObject;
    GameCore::HandicapTypes Handicap;
    GameCore::ImprovementTypes Improvement;
    GameCore::MinorCivBonusTypes MinorCivType;
    GameCore::PlayerTypes Opponent;
    GameCore::PolicyTypes Policy;
    GameCore::ReligionTypes Religion;
    GameCore::ResourceTypes Resource;
    GameCore::TechTypes Technology;
    GameCore::UnitOperationTypes UnitOperation;
    GameCore::UnitPromotionClassTypes UnitPromotionClass;
    GameCore::UnitTypes Unit1;
    GameCore::UnitTypes Unit2;
    GameCore::YieldTypes Yield;
    GameCore::ProjectTypes Project;
    GameCore::GreatPersonClassTypes GreatPersonClass;
    const GameCore::City::Instance * City;
    const GameCore::District::Instance * DistrictInstance;
    const GameCore::Player::Instance * Player;
    const GameCore::Map::Plot::Instance * Plot;
    const GameCore::Unit::Instance * Unit;
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > UnitList;
    bool BestImprovement;
    int StartTurn;
    int TimeHorizon;
    float DiscountRate;
    int ExpectedBonusValue;
    int ExpectedTurnsToMeet;
    int AnalysisDepth;
    GameCore::AI::CollectionIndexData CollectionIndex;
    // XP2 declaration 0x20e7cc0
    GameModifierAnalysis();
};

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameCore::AI {

struct GameModifierAnalysis;

// XP2 GameEffects.h. The enclosing DIE lacks a definition. Its 210
// derived records agree on slots 0 and 1. Pure status and public
// access follow include/GameCore/AI/GameEffectAnalysis.hpp. Derived
// types name AnalysisData directly, ruling out the default private
// access printed for the declaration-only outer class.
class GameEffectAnalysis {
public:
    struct AnalysisData {
        // XP2 declaration 0x20df110
        AnalysisData() = default;
        // XP2 declaration 0x20e0c40
        // XP2 declaration 0x20e2340
        virtual ~AnalysisData();
    };

    virtual AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const = 0;
    virtual bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData,
                         AiMapChanges& changes) const = 0;
    // XP2 declaration 0x20e0c00
    virtual bool AnalyzeDefault(GameModifierAnalysis& analysis, const AnalysisData* data) const;
};

C6_ASSERT(sizeof(GameEffectAnalysis::AnalysisData) == 8);

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"

namespace GameCore::AI {

struct GameModifierAnalysis;

// XP2 GameEffects.h. All 66 derived records agree on slots 0 and 1.
// The outer DIE supplies DataPtr and slot 2. Derived classes name
// both nested types, so the default private access on the incomplete
// DIE is unreliable. Public access and pure status follow the existing
// GameRequirementAnalysis reconstruction.
class GameRequirementAnalysis {
public:
    struct AnalysisData {
        // XP2 declaration 0x20f38b0
        AnalysisData() = default;
        // XP2 declaration 0x20f38e0
        // XP2 declaration 0x20f39b0
        virtual ~AnalysisData();
    };
    using DataPtr = const AnalysisData*;

    virtual DataPtr InitializeData(const GameEffects::Arguments& arguments,
                                   const GameEffects::ArgumentList& newArguments) const = 0;
    virtual bool MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data,
                                  AiMapChanges& changes) const = 0;
    // XP2 declaration 0x20f3800
    virtual DataPtr clone(DataPtr data) const;
};

C6_ASSERT(sizeof(GameRequirementAnalysis::AnalysisData) == 8);

} // namespace GameCore::AI

#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class GameRequirementSetAnalyzer {
public:
    struct RequirementInfo;
private:
    enum class TestType : int { ALL = 0, ANY = 1, NONE = 2, };
public:
    struct RequirementInfo {
        GameCore::AI::GameRequirementAnalysis * Requirement;
        GameCore::AI::GameRequirementAnalysis::DataPtr Data;
        bool InvertResult;
        // XP2 declaration 0x20eb0a0
        RequirementInfo();
    };
private:
    GameCore::AI::GameRequirementSetAnalyzer::TestType m_setType;
    ::Types::Vector<GameCore::AI::GameRequirementSetAnalyzer::RequirementInfo, ::Types::LinearAlloc::Default<1, 0> > m_requirements;
public:
    GameRequirementSetAnalyzer();
    // XP2 declaration 0x20e4080
    GameRequirementSetAnalyzer(GameEffects::RequirementSetDefinitionReference & definition, std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis *, std::MSVC2012::hash<unsigned int>, std::equal_to<unsigned int>, std::allocator<std::pair<const unsigned int, GameCore::AI::GameRequirementAnalysis *> > > & analyzers);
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
};

} // namespace GameCore::AI

namespace GameCore::AI { class GameCollectionAnalysis; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::AI {

struct ModifierAnalyzer {
    GameCore::AI::GameEffectAnalysis * EffectAnalyzer;
    GameCore::AI::GameCollectionAnalysis * CollectionAnalyzer;
    uint SubjectRequirementHash;
    GameEffects::ModifierId ModifierId;
    GameCore::AI::GameEffectAnalysis::AnalysisData * EffectAnalyzerData;
    // XP2 declaration 0x20e7c70
    ModifierAnalyzer();
    // XP2 declaration 0x20e7c90
    ~ModifierAnalyzer();
};

} // namespace GameCore::AI

namespace GameCore::AI { class GameCollectionAnalysis; }
namespace GameCore::AI { class GameEffectAnalysis; }
namespace GameCore::AI { struct GameModifierAnalysis; }
namespace GameCore::AI { class GameRequirementAnalysis; }
namespace GameCore::AI { class GameRequirementSetAnalyzer; }
namespace GameCore::AI { struct ModifierAnalyzer; }

namespace GameCore::AI {

class GameEffectAnalyzer {
    std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis *, std::MSVC2012::hash<unsigned int>, std::equal_to<unsigned int>, std::allocator<std::pair<const unsigned int, GameCore::AI::GameEffectAnalysis *> > > m_effectAnalyzers;
    std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis *, std::MSVC2012::hash<unsigned int>, std::equal_to<unsigned int>, std::allocator<std::pair<const unsigned int, GameCore::AI::GameCollectionAnalysis *> > > m_collectionAnalyzers;
    std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis *, std::MSVC2012::hash<unsigned int>, std::equal_to<unsigned int>, std::allocator<std::pair<const unsigned int, GameCore::AI::GameRequirementAnalysis *> > > m_requirementAnalyzers;
    std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementSetAnalyzer, std::MSVC2012::hash<unsigned int>, std::equal_to<unsigned int>, std::allocator<std::pair<const unsigned int, GameCore::AI::GameRequirementSetAnalyzer> > > m_requirementSetAnalyzers;
public:
    // XP2 declaration 0x20e4650
    GameEffectAnalyzer();
    // XP2 declaration 0x20e7c20
    ~GameEffectAnalyzer();
    // XP2 declaration 0x20e7d60
    bool InitializeModifierAnalysis(const GameEffects::ModifierDefinitionReference & mod, GameCore::AI::ModifierAnalyzer & analyzer);
    // XP2 declaration 0x20e7f70
    static bool AnalyzeModifier(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::ModifierAnalyzer & analyzer, GameCore::AI::AiMapChanges & changes);
};

// Linux XP2 RVA 0x20e8bd0
inline CollectionIndexData::CollectionIndexData()
    : FoundItem(false), IteratorIndex(0), IteratorIndex2(0), IteratorIndex3(0) {}

// GameEffects.h:110 spans columns 29–31. A null statement accounts
// for the vptr store that Clang 6 omits for an empty body.
// Linux XP2 RVA 0x20e0c40
// Linux XP2 RVA 0x20e2340
inline GameEffectAnalysis::AnalysisData::~AnalysisData() {;}

// GameEffects.h:134 spans columns 29–31. A null statement accounts
// for the vptr store that Clang 6 omits for an empty body.
// Linux XP2 RVA 0x20f38e0
// Linux XP2 RVA 0x20f39b0
inline GameRequirementAnalysis::AnalysisData::~AnalysisData() {;}

}

namespace GameCore::AI {

// Linux XP2 RVA 0x20eb0a0
inline GameRequirementSetAnalyzer::RequirementInfo::RequirementInfo()
    : Requirement(nullptr), Data(nullptr), InvertResult(false) {}

struct GameModifierAnalysis;

// XP2 only forward declares the base. All 28 derived records agree
// on these signatures and slot indices, starting at 0. Pure status
// and access are inferred from the derived classes.
class GameCollectionAnalysis {
public:
    virtual void Reset(GameModifierAnalysis& analysis) const = 0;
    virtual bool GetNext(GameModifierAnalysis& analysis) const = 0;
    virtual void ClearCollection(GameModifierAnalysis& analysis) const = 0;
};

// Linux XP2 RVA 0x20f3800
inline GameRequirementAnalysis::DataPtr GameRequirementAnalysis::clone(DataPtr) const {
    return nullptr;
}

} // namespace GameCore::AI

namespace GameCore::AI {

inline bool GameEffectAnalysis::AnalyzeDefault(GameModifierAnalysis&, const AnalysisData*) const {
    return true;
}

} // namespace GameCore::AI
