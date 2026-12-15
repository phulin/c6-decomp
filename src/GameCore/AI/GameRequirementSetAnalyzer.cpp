#include "GameCore/AI/GameRequirementSetAnalyzer.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20e4080
GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(GameEffects::RequirementSetDefinitionReference& definition, std::unordered_map<unsigned, GameRequirementAnalysis*>& analyzers) {
    static const auto testAny = Utilities::MakeHash("REQUIREMENTSET_TEST_ANY");
    static const auto testNone = Utilities::MakeHash("REQUIREMENTSET_TEST_NONE");
    const auto& system = Context::Globals::GetGame()->effects->GetRequirementSystem();
    const auto type = definition->GetTypeId();
    if (type == testAny) m_setType = TestType::ANY;
    else if (type == testNone) m_setType = TestType::NONE;

    m_requirements.reserve(definition->GetRequirements().size());
    for (const auto& id : definition->GetRequirements()) {
        const auto leaf = system.GetRequirementDefinition(id);
        if (!leaf) continue;
        const auto found = analyzers.find(leaf->GetTypeId());
        if (found == analyzers.end()) continue;

        const auto& ordered = leaf->GetArguments();
        GameEffects::Arguments arguments;
        arguments.reserve(ordered.size());
        for (const auto& arg : ordered) arguments[arg.name] = arg.value;

        auto& info = m_requirements.emplace_back();
        info.Requirement = found->second;
        info.Data = info.Requirement->InitializeData(arguments, ordered);
        info.InvertResult = leaf->IsInverse();
    }
}

// Linux XP2 RVA 0x20e43e0
GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(const GameRequirementSetAnalyzer& rhs) {
    *this = rhs;
}

// Linux XP2 RVA 0x20e4430
GameRequirementSetAnalyzer& GameRequirementSetAnalyzer::operator=(const GameRequirementSetAnalyzer& rhs) {
    if (this == &rhs) return *this;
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

// Linux XP2 RVA 0x20e44c0
GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(GameRequirementSetAnalyzer&& rhs) {
    *this = std::move(rhs);
}

// Linux XP2 RVA 0x20e4510
GameRequirementSetAnalyzer& GameRequirementSetAnalyzer::operator=(GameRequirementSetAnalyzer&& rhs) {
    m_setType = rhs.m_setType;
    m_requirements = std::move(rhs.m_requirements);
    return *this;
}

// Linux XP2 RVA 0x20e4530
GameRequirementSetAnalyzer::~GameRequirementSetAnalyzer() {
    for (auto& info : m_requirements) {
        delete info.Data;
        info.Data = nullptr;
    }
}

// Linux XP2 RVA 0x20e4590
bool GameRequirementSetAnalyzer::MeetsRequirements(GameModifierAnalysis& analysis, AiMapChanges& changes) const {
    for (const auto& info : m_requirements) {
        const bool met = info.Requirement->MeetsRequirement(analysis, info.Data, changes) != info.InvertResult;
        if (met && m_setType == TestType::ANY) return true;
        if (met && m_setType == TestType::NONE) return false;
        if (!met && m_setType == TestType::ALL) return false;
    }
    return m_setType != TestType::ANY;
}

// Linux XP2 RVA 0x20eb0a0
GameRequirementSetAnalyzer::RequirementInfo::RequirementInfo()
    : Requirement(nullptr), Data(nullptr), InvertResult(false) {}

GameRequirementSetAnalyzer::RequirementInfo::RequirementInfo(RequirementInfo&& other) noexcept
    : Requirement(other.Requirement), Data(std::exchange(other.Data, nullptr)), InvertResult(other.InvertResult) {}

GameRequirementSetAnalyzer::RequirementInfo::~RequirementInfo() { delete Data; }

} // namespace GameCore::AI
