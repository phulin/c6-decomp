#include "GameCore/AI/AdjustBanCityProductionEffect.hpp"

#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c3700
GameEffectAnalysis::AnalysisData* AdjustBanCityProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto data = std::make_unique<ProductionData>();
    data->bannedBuilding = BuildingTypes(processor.GetDefinitionIndex("BuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX));
    data->bannedDistrict = DistrictTypes(processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX));
    data->bannedProject = ProjectTypes(processor.GetDefinitionIndex("ProjectType", Definitions::GetProjectDefinitions(), UINT32_MAX));
    data->banAllDistrictBuildings = processor.GetBooleanValue("BanDistrictBuildings", false);
    return data.release();
}

// Linux XP2 RVA 0x20c3860
bool AdjustBanCityProductionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const ProductionData*>(baseData);
    if (!data) return false;
    analysis.ExpectedBonusValue = 0;
    if (!analysis.Player || analysis.Player->GetID() != int(analysis.Opponent)) return true;
    int score = 0;
    for (const auto& [id, city] : analysis.Player->GetCities()->GetList()) {
        if (data->bannedBuilding != BuildingTypes{-1})
            score += city.GetBuildings().HasBuilding(int(data->bannedBuilding)) ? 1 : -1;
        const auto* districts = city.GetDistricts().production;
        const auto has = [&](int type) {
            return districts && districts->GetNumDistrictsOfType(type, true, true) > 0;
        };
        if (data->bannedProject != ProjectTypes{-1}) {
            const auto* project = Definitions::GetProjectDefinitions().At(unsigned(data->bannedProject));
            const auto* prerequisite = project->GetPrereqDistrictReference();
            if (prerequisite && prerequisite->GetCollectionIndex() != UINT32_MAX)
                score += has(int(prerequisite->GetCollectionIndex())) ? -1 : 1;
        }
        const int type = int(data->bannedDistrict);
        if (type == -1) continue;
        if (!data->banAllDistrictBuildings) {
            score += has(type) ? 1 : -1;
        } else {
            score -= 3;
            if (has(type)) {
                std::vector<int> buildings;
                const auto* district = districts->GetDistrict(type, true);
                city.GetBuildings().GetBuildingsAtLocation(district->plot, buildings);
                score += 2 * int(buildings.size());
            }
        }
    }
    analysis.ExpectedBonusValue = 50 * std::max(0, score);
    return true;
}

// Linux XP2 RVA 0x20de1e0
AdjustBanCityProductionEffect::ProductionData::ProductionData() = default;

// Linux XP2 RVA 0x20e1270
AdjustBanCityProductionEffect::ProductionData::~ProductionData() = default;

} // namespace GameCore::AI
