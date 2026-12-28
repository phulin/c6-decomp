#include "Platform/Memory.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/PlotDistrictTagRequirement.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "au/GameCore/AI/PlotDistrictTagRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0110
GameRequirementAnalysis::DataPtr PlotDistrictTagRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    DistrictTagData* data = nullptr;
    const auto tagIt = arguments.find("Tag");
    if (tagIt != arguments.end()) {

        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            1158, 0x33, 0) DistrictTagData;
        data->m_tag = tagIt->second.c_str();
    }
    return data;
}

// Linux XP2 RVA 0x20f0220
bool PlotDistrictTagRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    if (!analysis.Plot) return false;

    const auto districtType = analysis.Plot->GetCityAttributes().GetDistrictType();
    if (!baseData || districtType == static_cast<GameCore::DistrictTypes>(-1)) return false;

    const String::Basic& neededTag = static_cast<const DistrictTagData*>(baseData)->m_tag;
    const auto& districtDefinitions = Definitions::GetDistrictDefinitions();
    const auto* district = districtDefinitions.At(
        static_cast<unsigned int>(analysis.Plot->GetCityAttributes().GetDistrictType()));
    const unsigned int districtTypeHash = district->GetTypeHash();
    const auto* tags = Context::Globals::GetTags();
    return tags->HasTag(districtTypeHash, neededTag.c_str());
}

// Linux XP2 RVA 0x20f02c0
GameRequirementAnalysis::DataPtr PlotDistrictTagRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1177, 0x33, 0) DistrictTagData;
    copy->m_tag = static_cast<const DistrictTagData*>(data)->m_tag;
    return copy;
}

} // namespace GameCore::AI
