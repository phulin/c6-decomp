#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/inc/GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "au/GameCore/AI/PlotImprovementTagRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0b70
GameRequirementAnalysis::DataPtr PlotImprovementTagRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    ImprovementTagData* data = nullptr;
    const auto tagIt = arguments.find("Tag");
    if (tagIt != arguments.end()) {

        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            1382, 0x33, 0) ImprovementTagData;
        data->m_tag = tagIt->second.c_str();
    }
    return data;
}

// Linux XP2 RVA 0x20f0c80
bool PlotImprovementTagRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    if (!analysis.Plot) return false;

    const auto improvementType = analysis.Plot->GetImprovementType();
    if (!baseData || improvementType == static_cast<GameCore::ImprovementTypes>(-1)) return false;

    const String::Basic& neededTag = static_cast<const ImprovementTagData*>(baseData)->m_tag;
    const auto& improvementDefinitions = Definitions::GetImprovementDefinitions();
    const auto* improvement = improvementDefinitions.At(
        static_cast<unsigned int>(analysis.Plot->GetImprovementType()));
    const unsigned int improvementTypeHash = improvement->GetTypeHash();
    const auto* tags = Context::Globals::GetTags();
    return tags->HasTag(improvementTypeHash, neededTag.c_str());
}

// Linux XP2 RVA 0x20f0d10
GameRequirementAnalysis::DataPtr PlotImprovementTagRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1401, 0x33, 0) ImprovementTagData;
    copy->m_tag = static_cast<const ImprovementTagData*>(data)->m_tag;
    return copy;
}

} // namespace GameCore::AI
