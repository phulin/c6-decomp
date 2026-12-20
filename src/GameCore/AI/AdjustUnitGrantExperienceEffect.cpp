#include "GameCore/AI/AdjustUnitGrantExperienceEffect.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Simulation/FoundCity/Player.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cdd60
GameEffectAnalysis::AnalysisData* AdjustUnitGrantExperienceEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto data = std::make_unique<XpData>();
    data->m_amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    return data.release();
}

// Linux XP2 RVA 0x20cde80
bool AdjustUnitGrantExperienceEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const XpData*>(baseData);
    if (!data) return false;
    const int type = analysis.Unit ? analysis.Unit->GetType() : int(analysis.Unit1);
    if (!analysis.Player) return true;
    const auto add = [&](int threshold, int level) {
        const auto fraction = data->m_amount < FixedPoint{0} ? FixedPoint{1}
            : std::min(FixedPoint{1}, data->m_amount / FixedPoint{threshold});
        const auto value = ValueManager::DiscountFixedAmount(fraction * FixedPoint{level},
                                                              FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    };
    // The simulator's Experience component carries the multiplier on live units.
    const auto firstLevel = [] {
        return int(3u * Context::Globals::GetParameters()->EXPERIENCE_NEEDED_FOR_NEXT_LEVEL_MULTIPLIER());
    };
    if (type != -1) {
        if (analysis.Unit) {
            const auto& xp = analysis.Unit->GetExperience();
            const int threshold = xp.GetExperienceForNextLevel();
            add(threshold, xp.GetLevel());
        } else {
            add(firstLevel(), 1);
        }
    } else {
        for (const auto& row : Definitions::GetUnitDefinitions()) {
            const auto candidate = UnitTypes(row->GetCollectionIndex());
            FixedPoint best{0};
            for (const auto& [id, city] : analysis.Player->GetCities()->GetList())
                best = std::max(best, city.GetCityBuildAI().CachedPresentValueOf(candidate));
            if (best > FixedPoint{0}) add(firstLevel(), 1);
        }
    }
    return true;
}

// Linux XP2 RVA 0x20df0e0
AdjustUnitGrantExperienceEffect::XpData::XpData() = default;

// Linux XP2 RVA 0x20e1a40
AdjustUnitGrantExperienceEffect::XpData::~XpData() = default;

} // namespace GameCore::AI
