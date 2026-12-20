#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/AI/AdjustCityUnitProductionEffect.hpp"
#include "GameCore/Player/Instance.hpp"

#include "GameCore/AI/CityUnitProductionAnalysis.hpp"
#include "GameCore/Definition/Era.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bf380
GameEffectAnalysis::AnalysisData* AdjustCityUnitProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    const auto& eras = Definitions::GetEraDefinitions();
    const auto start = processor.GetDefinitionIndex("StartEra", eras, UINT32_MAX);
    const auto end = processor.GetDefinitionIndex("EndEra", eras, UINT32_MAX);
    const float multiplier = float(amount) * 0.01f;
    if (!multiplier) return nullptr;
    auto data = std::make_unique<CityUnitsData>();
    data->m_amount = multiplier;
    data->m_startEra = EraTypes(int(start));
    data->m_endEra = EraTypes(int(end));
    return data.release();
}

// Linux XP2 RVA 0x20bf540
bool AdjustCityUnitProductionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CityUnitsData*>(baseData);
    if (!data || !analysis.City) return false;
    const auto* player = analysis.Player;
    if (!player) {
        const auto& districts = analysis.City->GetDistricts();
        if (districts.world && districts.parent) player = districts.GetPlayer();
        else if (districts.production) player = districts.production->Roster().owner.get();
    }
    if (!player) return false;
    if (player->GetEra() < int(data->m_startEra) && data->m_startEra != EraTypes{-1}) return true;
    if (player->GetEra() > int(data->m_endEra) && data->m_endEra != EraTypes{-1}) return true;
    return Simulation::YieldAnalysis::AddUnitProduction(analysis, data->m_amount);
}

// Linux XP2 RVA 0x20ddaf0
AdjustCityUnitProductionEffect::CityUnitsData::CityUnitsData() = default;

// Linux XP2 RVA 0x20e0df0
AdjustCityUnitProductionEffect::CityUnitsData::~CityUnitsData() = default;

} // namespace GameCore::AI
