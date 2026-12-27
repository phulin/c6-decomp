#include "Platform/Memory.hpp"
#include "GameCore/AI/GrantRandomCivicBoostEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Era.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/GrantRandomCivicBoostEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_CULTURE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d5e20
GameEffectAnalysis::AnalysisData* GrantRandomCivicBoostEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    BoostData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto start = processor.GetDefinitionIndex("StartEraType", Definitions::GetEraDefinitions(), UINT32_MAX);
    const auto end = processor.GetDefinitionIndex("EndEraType", Definitions::GetEraDefinitions(), UINT32_MAX);
    if (!amount || start == UINT32_MAX || end == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7134, 0x33, 0) BoostData;
    data->m_amount = amount;
    data->m_startEra = EraTypes(start);
    data->m_endEra = EraTypes(end);
    return data;
}

// Linux XP2 RVA 0x20d5fa0
bool GrantRandomCivicBoostEffect::Analyze(
    GameModifierAnalysis& analysis,
    const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    const BoostData* const data = static_cast<const BoostData*>(baseData);
    if (!analysis.Player) return true;

    const auto& eraDefinitions = Definitions::GetEraDefinitions();
    const auto* const& startEraDef = eraDefinitions.At(static_cast<uint32_t>(data->m_startEra));
    const auto* const& endEraDef = eraDefinitions.At(static_cast<uint32_t>(data->m_endEra));
    const Player::Culture& playerCivics = analysis.Player->GetCulture();
    FixedPoint bonus{0};
    int numBoosts = 0;
    if (startEraDef && endEraDef) {
        for (auto* const& era : eraDefinitions) {
            if (era->GetChronologyIndex() < startEraDef->GetChronologyIndex()) continue;
            if (era->GetChronologyIndex() > endEraDef->GetChronologyIndex()) continue;
            for (const auto* const& civic : era->GetCivicCollectionReference()) {
                if (!civic) continue;
                if (!Boost::Manager::HasBoost(civic)) continue;
                const CivicTypes civicType = static_cast<CivicTypes>(civic->GetCollectionIndex());
                if (playerCivics.HasCivic(civicType)) continue;
                if (playerCivics.HasBoostBeenTriggered(civicType)) continue;
                for (const auto* const& boost : civic->GetBoostCollectionRef()) {
                    if (!boost) continue;
                    bonus += FixedPoint{Boost::Manager::GetBoostValue(boost)};
                    ++numBoosts;
                }
            }
        }
    }

    if (numBoosts > 0) {
        bonus /= FixedPoint{numBoosts};
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            ValueManager::NormalizeYields(bonus, YIELD_CULTURE, analysis.Player),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    }
    return true;
}

} // namespace GameCore::AI
