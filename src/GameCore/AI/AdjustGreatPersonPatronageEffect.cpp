#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustGreatPersonPatronageEffect.hpp"

#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d3610
GameEffectAnalysis::AnalysisData* AdjustGreatPersonPatronageEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<PatronageData>();
    data->yieldType = YieldTypes(int(processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX)));
    data->m_amount = amount;
    return data.release();
}

// Linux XP2 RVA 0x20d3740
bool AdjustGreatPersonPatronageEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto& data = *static_cast<const PatronageData*>(baseData);
    const auto yield = data.yieldType == YieldTypes{-1} ? analysis.Yield : data.yieldType;
    if (yield == YieldTypes{-1}) return false;
    const auto* game = analysis.Player ? analysis.Player->game : nullptr;
    if (!game || !game->components) return false;
    const auto* people = Game::GreatPeople::Get(*game->components);
    if (!people) return false;
    FixedPoint best{-1};
    for (const auto& row : Definitions::GetGreatPersonClassDefinitions()) {
        const int person = people->GetAvailablePersonByClass(row->GetCollectionIndex());
        if (person == -1) continue;
        const auto* points = analysis.Player->GetGreatPeoplePoints();
        if (!points) return false;
        const FixedPoint cost{people->GetPatronizeCost(*points, person, int(yield))};
        if (best < cost) best = cost;
    }
    const auto amount = best.ScaleByPercentage(FixedPoint{data.m_amount}, nullptr) * FixedPoint{0.5f};
    const auto value = ValueManager::DiscountFixedAmount(amount, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20dfd80
AdjustGreatPersonPatronageEffect::PatronageData::PatronageData() = default;

// Linux XP2 RVA 0x20e1fa0
AdjustGreatPersonPatronageEffect::PatronageData::~PatronageData() = default;

} // namespace GameCore::AI
