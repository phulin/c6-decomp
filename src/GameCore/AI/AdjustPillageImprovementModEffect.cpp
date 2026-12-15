#include "GameCore/AI/AdjustPillageImprovementModEffect.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "Simulation/PillageAnalysis.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20dacf0
GameEffectAnalysis::AnalysisData* AdjustPillageImprovementModEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<PillageModData>();
    data->m_Amount = amount;
    return data.release();
}

// Linux XP2 RVA 0x20dade0
bool AdjustPillageImprovementModEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const PillageModData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    Simulation::PillageAnalysis::Analyze(analysis, data->m_Amount, [&](const City::Instance& city, const Map::Instance& map) {
        // XP2 repeats the owner's entire improvement list for each known city.
        const auto* owner = analysis.Player->game->GetPlayer(city.GetOwner());
        const auto* improvements = owner ? owner->GetImprovements() : nullptr;
        if (!improvements) throw std::logic_error("pillage valuation needs the owner's improvement list");
        unsigned plunder = 0;
        for (int index : improvements->GetImprovementPlots()) {
            const auto* plot = map.BorrowPlot(index);
            if (!plot) continue;
            const auto type = unsigned(plot->GetImprovementType());
            plunder += unsigned(Definitions::GetImprovementDefinitions().At(type)->GetPlunderAmount());
        }
        return plunder;
    });
    return true;
}

// Linux XP2 RVA 0x20e0960
AdjustPillageImprovementModEffect::PillageModData::PillageModData() = default;

// Linux XP2 RVA 0x20e2a50
AdjustPillageImprovementModEffect::PillageModData::~PillageModData() = default;

} // namespace GameCore::AI
