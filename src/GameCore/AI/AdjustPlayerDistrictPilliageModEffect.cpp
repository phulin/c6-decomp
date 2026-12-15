#include "GameCore/AI/AdjustPlayerDistrictPilliageModEffect.hpp"

#include "GameCore/Definition/District.hpp"
#include "Simulation/PillageAnalysis.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20da2a0
GameEffectAnalysis::AnalysisData* AdjustPlayerDistrictPilliageModEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<PillageModData>();
    data->m_Amount = amount;
    return data.release();
}

// Linux XP2 RVA 0x20da390
bool AdjustPlayerDistrictPilliageModEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const PillageModData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    Simulation::PillageAnalysis::Analyze(analysis, data->m_Amount, [](const City::Instance& city, const Map::Instance&) {
        unsigned plunder = 0;
        const auto& districts = city.GetDistricts();
        for (auto id : districts) {
            const auto* district = districts.GetDistrictByID(id);
            plunder += unsigned(Definitions::GetDistrictDefinitions().At(district->GetType())->GetPlunderAmount());
        }
        return plunder;
    });
    return true;
}

// Linux XP2 RVA 0x20e08b0
AdjustPlayerDistrictPilliageModEffect::PillageModData::PillageModData() = default;

// Linux XP2 RVA 0x20e29d0
AdjustPlayerDistrictPilliageModEffect::PillageModData::~PillageModData() = default;

} // namespace GameCore::AI
