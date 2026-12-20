#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustResourceAccumulationEffect.hpp"

#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d6c60
GameEffectAnalysis::AnalysisData* AdjustResourceAccumulationEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    const auto resource = processor.GetDefinitionIndex("ResourceType", Definitions::GetResourceDefinitions(), UINT32_MAX);
    if (!amount) return nullptr;
    auto data = std::make_unique<PlayerResourceAccumulationtData>();
    data->m_amount = amount;
    data->eResource = ResourceTypes(resource);
    return data.release();
}

// Linux XP2 RVA 0x20d6d90
bool AdjustResourceAccumulationEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const PlayerResourceAccumulationtData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const auto* stock = analysis.Player->GetResources();
    if (!stock) return false;
    const auto add = [&](ResourceTypes resource) {
        const int owned = stock->GetResourceAmount(int(resource), Simulation::ResourceOwnership::Owned, true);
        const int gain = int(unsigned(owned) * unsigned(data->m_amount));
        const auto value = ValueManager::GainResourceValue(*analysis.Player, resource, gain,
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    };
    if (data->eResource != ResourceTypes{-1}) {
        add(data->eResource);
    } else {
        for (const auto& row : Definitions::GetResourceDefinitions()) {
            if (!row) continue;
            const auto* consumption = Definitions::GetResource_ConsumptionDefinitions().Find(row->GetTypeHash());
            if (consumption && consumption->IsAccumulate()) add(ResourceTypes(row->GetCollectionIndex()));
        }
    }
    return true;
}

// Linux XP2 RVA 0x20e0200
AdjustResourceAccumulationEffect::PlayerResourceAccumulationtData::PlayerResourceAccumulationtData() = default;

// Linux XP2 RVA 0x20e22a0
AdjustResourceAccumulationEffect::PlayerResourceAccumulationtData::~PlayerResourceAccumulationtData() = default;

} // namespace GameCore::AI
