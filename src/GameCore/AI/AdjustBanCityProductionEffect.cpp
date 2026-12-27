#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustBanCityProductionEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definition/Project.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "Types/Vector.inl"
#include "au/GameCore/AI/AdjustBanCityProductionEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c3700
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustBanCityProductionEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2112, 0x33, 0) ProductionData;
    data->bannedBuilding = BuildingTypes(processor.GetDefinitionIndex("BuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX));
    data->bannedDistrict = DistrictTypes(processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX));
    data->bannedProject = ProjectTypes(processor.GetDefinitionIndex("ProjectType", Definitions::GetProjectDefinitions(), UINT32_MAX));
    data->banAllDistrictBuildings = processor.GetBooleanValue("BanDistrictBuildings", false);
    return data;
}

// Linux XP2 RVA 0x20c3860
bool AdjustBanCityProductionEffect::Analyze(GameModifierAnalysis & analysis, const GameEffectAnalysis::AnalysisData * baseData, AiMapChanges &) const {
    if (!baseData) return false;

    const auto * data = static_cast<const ProductionData *>(baseData);
    int netCities = 0;
    if (analysis.Player && analysis.Player->GetID() == analysis.Opponent) {
        for (const auto & city : analysis.Player->GetCities()) {
            if (data->bannedBuilding != BuildingTypes(UINT32_MAX)) {
                if (city.GetBuildings().HasBuilding(data->bannedBuilding)) ++netCities;
                else --netCities;
            }

            if (data->bannedProject != ProjectTypes(UINT32_MAX)) {
                const auto & projectDef = Definitions::GetProjectDefinitions().At(static_cast<uint32_t>(data->bannedProject));
                if (projectDef->GetPrereqDistrictReference()) {
                    const DistrictTypes neededDistrict = DistrictTypes(
                        projectDef->GetPrereqDistrictReference()->GetCollectionIndex());
                    if (neededDistrict != DistrictTypes(UINT32_MAX)) {
                        if (city.GetDistricts().HasDistrict(neededDistrict, true, true)) --netCities;
                        else ++netCities;
                    }
                }
            }

            if (data->bannedDistrict != DistrictTypes(UINT32_MAX)) {
                const bool banAllDistrictBuildings = data->banAllDistrictBuildings;
                const bool hasDistrict = city.GetDistricts().HasDistrict(data->bannedDistrict, true, true);
                if (banAllDistrictBuildings) {
                    if (hasDistrict) {
                        const auto & district = city.GetDistricts().GetDistrict(data->bannedDistrict, true);
                        ::Types::Vector<BuildingTypes, ::Types::LinearAlloc::Default<1, 0> > buildingList;
                        city.GetBuildings().GetBuildingsAtLocation(district->GetPlot()->GetIndex(), buildingList);
                        netCities += 2 * buildingList.size();
                        netCities -= 3;
                    } else {
                        netCities -= 3;
                    }
                } else {
                    if (hasDistrict) {
                        ++netCities;
                    } else {
                        --netCities;
                    }
                }
            }
        }
    }

    analysis.ExpectedBonusValue = 50 * (netCities < 0 ? 0 : netCities);
    return true;
}

} // namespace GameCore::AI
