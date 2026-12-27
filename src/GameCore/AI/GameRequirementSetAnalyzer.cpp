#include "GameCore/AI/GameRequirementSetAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Types/Vector.inl"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#include "GameEffects/IRequirementDefinition.hpp"
#include "GameEffects/IRequirementSetDefinition.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "MSVC2012.inl"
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

// Linux XP2 RVA 0x20e43e0
GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(
    const GameCore::AI::GameRequirementSetAnalyzer& rhs)
    : m_setType(TestType::ALL) {
    *this = rhs;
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

namespace GameCore::AI {

// Linux XP2 RVA 0x20e4430
GameCore::AI::GameRequirementSetAnalyzer & GameRequirementSetAnalyzer::operator=(const GameCore::AI::GameRequirementSetAnalyzer & rhs) {
    m_setType = rhs.m_setType;
    // XP2 appends clones and leaves each new inversion flag at its default.
    m_requirements.reserve(rhs.m_requirements.size());
    for (const auto& source : rhs.m_requirements) {
        auto& info = m_requirements.emplace_back();
        info.Requirement = source.Requirement;
        info.Data = info.Requirement->clone(source.Data);
    }
    return *this;
}

// Linux XP2 RVA 0x20e4510
GameCore::AI::GameRequirementSetAnalyzer & GameRequirementSetAnalyzer::operator=(GameCore::AI::GameRequirementSetAnalyzer && rhs) {
    m_setType = rhs.m_setType;
    m_requirements = std::move(rhs.m_requirements);
    return *this;
}

} // namespace GameCore::AI
