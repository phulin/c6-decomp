#include "Platform/Memory.hpp"
#include "GameCore/AI/GrantRandomTechBoostEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Era.inl"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/GrantRandomTechBoostEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_SCIENCE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d59c0
GameEffectAnalysis::AnalysisData* GrantRandomTechBoostEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    BoostData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto start = processor.GetDefinitionIndex("StartEraType", Definitions::GetEraDefinitions(), UINT32_MAX);
    const auto end = processor.GetDefinitionIndex("EndEraType", Definitions::GetEraDefinitions(), UINT32_MAX);
    if (!amount || start == UINT32_MAX || end == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7054, 0x33, 0) BoostData;
    data->m_amount = amount;
    data->m_startEra = EraTypes(start);
    data->m_endEra = EraTypes(end);
    return data;
}

// Linux XP2 RVA 0x20d5b40
bool GrantRandomTechBoostEffect::Analyze(
    GameModifierAnalysis& analysis,
    const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    const BoostData* const data = static_cast<const BoostData*>(baseData);
    if (!analysis.Player) return true;

    const auto& eraDefinitions = Definitions::GetEraDefinitions();
    const auto* const& startEraDef = eraDefinitions.At(static_cast<uint32_t>(data->m_startEra));
    const auto* const& endEraDef = eraDefinitions.At(static_cast<uint32_t>(data->m_endEra));
    const Player::Techs& playerTechs = analysis.Player->GetTechs();
    FixedPoint bonus{0};
    int numBoosts = 0;
    if (startEraDef && endEraDef) {
        for (auto* const& era : eraDefinitions) {
            if (era->GetChronologyIndex() < startEraDef->GetChronologyIndex()) continue;
            if (era->GetChronologyIndex() > endEraDef->GetChronologyIndex()) continue;
            for (const auto* const& tech : era->GetTechCollectionReference()) {
                if (!tech) continue;
                if (!Boost::Manager::HasBoost(tech)) continue;
                const TechTypes techType = static_cast<TechTypes>(tech->GetCollectionIndex());
                if (playerTechs.HasTech(techType)) continue;
                if (playerTechs.HasBoostBeenTriggered(techType)) continue;
                for (const auto* const& boost : tech->GetBoostCollectionReference()) {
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
            ValueManager::NormalizeYields(bonus, YIELD_SCIENCE, analysis.Player),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    }
    return true;
}

} // namespace GameCore::AI
