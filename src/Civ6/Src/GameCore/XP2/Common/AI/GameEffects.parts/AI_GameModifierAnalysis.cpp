#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "au/GameCore/AI/GameModifierAnalysis.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20e7cc0
GameModifierAnalysis::GameModifierAnalysis()
    : Belief(static_cast<GameCore::BeliefTypes>(-1)),
      Building(static_cast<GameCore::BuildingTypes>(-1)),
      Count(0),
      CityId(),
      Civic(static_cast<GameCore::CivicTypes>(-1)),
      District(static_cast<GameCore::DistrictTypes>(-1)),
      Feature(static_cast<GameCore::FeatureTypes>(-1)),
      Governor(static_cast<GameCore::GovernorTypes>(-1)),
      Government(static_cast<GameCore::GovernmentTypes>(-1)),
      GovernmentSlot(static_cast<GameCore::GovernmentSlotTypes>(-1)),
      GreatWorkObject(static_cast<GameCore::GreatWorkObjectTypes>(-1)),
      Handicap(static_cast<GameCore::HandicapTypes>(-1)),
      Improvement(static_cast<GameCore::ImprovementTypes>(-1)),
      MinorCivType(static_cast<GameCore::MinorCivBonusTypes>(-1)),
      Opponent(static_cast<GameCore::PlayerTypes>(-1)),
      Policy(static_cast<GameCore::PolicyTypes>(-1)),
      Religion(static_cast<GameCore::ReligionTypes>(-1)),
      Resource(static_cast<GameCore::ResourceTypes>(-1)),
      Technology(static_cast<GameCore::TechTypes>(-1)),
      UnitOperation(static_cast<GameCore::UnitOperationTypes>(-1)),
      UnitPromotionClass(static_cast<GameCore::UnitPromotionClassTypes>(-1)),
      Unit1(static_cast<GameCore::UnitTypes>(-1)),
      Unit2(static_cast<GameCore::UnitTypes>(-1)),
      Yield(static_cast<GameCore::YieldTypes>(-1)),
      Project(static_cast<GameCore::ProjectTypes>(-1)),
      GreatPersonClass(static_cast<GameCore::GreatPersonClassTypes>(-1)),
      City(nullptr),
      DistrictInstance(nullptr),
      Player(nullptr),
      Plot(nullptr),
      Unit(nullptr),
      UnitList(),
      BestImprovement(false),
      StartTurn(0),
      TimeHorizon(1),
      DiscountRate(0.0f),
      ExpectedBonusValue(0),
      ExpectedTurnsToMeet(0),
      AnalysisDepth(0),
      CollectionIndex() {}

} // namespace GameCore::AI

// Linux XP2 RVA 0x20e4050
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::GameModifierAnalysis & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("Modifier Analysis");
    return saveTo;
}

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "au/GameCore/AI/GameRequirementSetAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20e4080
GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(
    GameEffects::RequirementSetDefinitionReference& definition,
    std::MSVC2012::unordered_map<
        unsigned int, GameCore::AI::GameRequirementAnalysis*,
        std::MSVC2012::hash<unsigned int>, std::equal_to<unsigned int>,
        std::allocator<std::pair<const unsigned int,
                                 GameCore::AI::GameRequirementAnalysis*>>>& analyzers)
    : m_setType(TestType::ALL) {
    static const unsigned int testAll = Utilities::MakeHash("REQUIREMENTSET_TEST_ALL");
    static const unsigned int testAny = Utilities::MakeHash("REQUIREMENTSET_TEST_ANY");
    static const unsigned int testNone = Utilities::MakeHash("REQUIREMENTSET_TEST_NONE");

    const auto& requirementSystem = Context::Globals::GetGame()->GetGameEffects()->GetRequirementSystem();
    const auto testId = definition->GetTypeId();
    static_cast<void>(testAll);
    m_setType = testId == testAny ? TestType::ANY
                                  : testId == testNone ? TestType::NONE : TestType::ALL;

    m_requirements.reserve(
        static_cast<unsigned int>(definition->GetRequirements().size()));
    for (const auto& req : definition->GetRequirements()) {
        const auto& requirementDef = requirementSystem.GetRequirementDefinition(req);
        if (requirementDef) {
            unsigned int requirementType = requirementDef->GetTypeId();
            auto reqFcn = analyzers._Mybase::find(requirementType);
            if (reqFcn != analyzers.end()) {
                const auto& newArgs = requirementDef->GetArguments();
                GameEffects::Arguments args;
                args.reserve(newArgs.size());
                for (const auto& arg : newArgs) {
                    args[arg.Name] = arg.Value;
                }

                auto& singleRequirement = m_requirements.emplace_back();
                singleRequirement.Requirement = reqFcn->second;
                singleRequirement.Data = reqFcn->second->InitializeData(args, newArgs);
                singleRequirement.InvertResult = requirementDef->IsInverse();
            }
        }
    }
}

// Linux XP2 RVA 0x20e4590
bool GameRequirementSetAnalyzer::MeetsRequirements(GameModifierAnalysis& analysis,
                                                    AiMapChanges& changes) const {
    bool retValue = m_setType != TestType::ANY;
    for (const auto& requirement : m_requirements) {
        const bool invertResult = requirement.InvertResult;
        bool meetsRequirement = requirement.Requirement->MeetsRequirement(
            analysis, requirement.Data, changes);
        if (invertResult) meetsRequirement = !meetsRequirement;
        if (!meetsRequirement) {
            if (m_setType == TestType::ALL) return false;
        } else {
            if (m_setType == TestType::ANY) return true;
            if (m_setType == TestType::NONE) return false;
        }
    }
    return retValue;
}

// Linux XP2 RVA 0x20e44c0
GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(
    GameCore::AI::GameRequirementSetAnalyzer&& rhs)
    : m_setType(TestType::ALL) {
    *this = std::move(rhs);
}

// Linux XP2 RVA 0x20e4530
GameRequirementSetAnalyzer::~GameRequirementSetAnalyzer() {
    for (auto& info : m_requirements) {
        delete info.Data;
        info.Data = nullptr;
    }
}

// Linux XP2 RVA 0x20eb0a0
GameRequirementSetAnalyzer::RequirementInfo::RequirementInfo()
    : Requirement(nullptr), Data(nullptr), InvertResult(false) {}

} // namespace GameCore::AI
