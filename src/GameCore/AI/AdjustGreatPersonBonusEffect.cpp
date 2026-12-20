#include "GameCore/AI/AdjustGreatPersonBonusEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c86e0
GameEffectAnalysis::AnalysisData* AdjustGreatPersonBonusEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    const auto bonus = processor.GetStringValue("BonusType", nullptr);
    if (!amount || bonus.empty()) return nullptr;
    auto data = std::make_unique<GpBonusData>();
    data->m_percentageBonus = float(amount) * 0.01f;
    data->m_bonusType = GovernmentBonusTypes(Utilities::MakeHash(bonus.c_str()));
    return data.release();
}

// Linux XP2 RVA 0x20c8880
bool AdjustGreatPersonBonusEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const GpBonusData*>(baseData);
    if (!data) return false;
    const auto* player = analysis.Player;
    if (!player) return true;
    FixedPoint value{0};
    const auto multiplier = data->m_percentageBonus;
    const auto stream = [&](FixedPoint income) {
        value += ValueManager::DiscountTimedIncomeStream(income, FixedPoint{analysis.DiscountRate},
                                                         analysis.StartTurn, analysis.TimeHorizon);
    };
    const auto pseudo = [&](FixedPoint amount, const char* name) {
        const auto type = PseudoYieldTypes{ValueManager::PseudoYieldIndex(name)};
        return ValueManager::NormalizePseudoYields(amount, type, player, PlayerTypes{-1});
    };
    const auto production = [] {
        return YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_PRODUCTION"));
    };
    const auto cityProduction = [&](const City::Instance& city) {
        const auto* build = city.m_pCityBuildAI;
        const auto* rates = city.yields ? &*city.yields : build ? build->yields : nullptr;
        if (!rates) throw std::logic_error("government bonus requires city production");
        return FixedPoint::FromRaw(rates->GetYield(int(production())));
    };
    const auto purchases = [&](FixedPoint balance, FixedPoint income) {
        const auto gold = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_GOLD"));
        value += ValueManager::DiscountFixedAmount(ValueManager::NormalizeYields(balance, gold, player),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        stream(ValueManager::NormalizeYields(income, gold, player));
    };
    switch (unsigned(data->m_bonusType)) {
    case 0x5953bf98u: { // Wonder construction
        FixedPoint best{0};
        for (const auto& [slot, city] : player->GetCities()->GetList())
            best = std::max(best, cityProduction(city));
        stream(best * pseudo(multiplier, "PSEUDOYIELD_WONDER"));
        // Native jumps at 0x20c8a48 and 0x20c8c7b retain both following bonuses.
        [[fallthrough]];
    }
    case 0xc819e0a3u: { // Combat experience
        const auto* units = player->GetUnits();
        if (!units) return false;
        const FixedPoint count{int(units->GetCount())};
        stream(pseudo(multiplier, "PSEUDOYIELD_UNIT_COMBAT") * count / FixedPoint{10});
        [[fallthrough]];
    }
    case 0xf8705d00u: { // Great People
        for (const auto& row : Definitions::GetGreatPersonClassDefinitions()) {
            const auto* points = player->GetGreatPeoplePoints();
            if (!points || !row->GetPseudoYieldReference()) return false;
            const auto earned = FixedPoint::FromRaw(points->GetPointsEarnedThisTurn(row->GetCollectionIndex()));
            const auto type = PseudoYieldTypes(int(row->GetPseudoYieldReference()->GetCollectionIndex()));
            stream(ValueManager::NormalizePseudoYields(multiplier * earned, type, player, PlayerTypes{-1}));
        }
        break;
    }
    case 0x3d5ff1a2u: { // Unit production
        FixedPoint total{0};
        for (const auto& [slot, city] : player->GetCities()->GetList())
            if (city.GetBuildQueue().GetCurrentProduction(Simulation::ProductionKind::unit) != -1)
                total += cityProduction(city);
        const auto weight = std::min(pseudo(FixedPoint{1}, "PSEUDOYIELD_UNIT_COMBAT"), FixedPoint{2});
        const auto amount = std::min(multiplier * total * weight, FixedPoint{75});
        stream(ValueManager::NormalizeYields(amount, production(), player));
        break;
    }
    case 0xbcfe99b8u: {
        FixedPoint total{0};
        int best = 0;
        for (const auto& [slot, city] : player->GetCities()->GetList()) {
            (void)city.GetCityBuildAI().GetBestProject(best);
            if (best > 0) total += FixedPoint::FromRaw(best);
        }
        stream(ValueManager::NormalizeYields(multiplier * total, production(), player));
        break;
    }
    case 0xc1a005d2u: { // All city production
        FixedPoint total{0};
        for (const auto& [slot, city] : player->GetCities()->GetList()) total += cityProduction(city);
        stream(ValueManager::NormalizeYields(multiplier * total, production(), player));
        break;
    }
    case 0xc25143f9u: { // Faith purchases use gold normalization and fixed fractions.
        const auto* upkeep = player->active_upkeep();
        if (!upkeep || !upkeep->faith) return false;
        const auto& faith = *upkeep->faith;
        if (!faith.player.HasCreatedReligion(faith.game)) break;
        const auto balance = FixedPoint::FromRaw(faith.inputs.world.players.at(player->GetID()).GetFaithBalance());
        const auto income = FixedPoint::FromRaw(faith.player.GetFaithYield(faith.game, faith.inputs));
        purchases(std::min(balance, FixedPoint{150}) * FixedPoint{0.1f},
                  std::min(income, FixedPoint{100}) * FixedPoint{0.2f});
        break;
    }
    case 0xe96ca959u: { // Envoys
        const auto* upkeep = player->active_upkeep();
        const auto* influence = player->GetInfluence();
        if (!upkeep || !influence) return false;
        const auto points = FixedPoint::FromRaw(influence->GetPointsPerTurn(upkeep->influence_context));
        stream(pseudo(points * multiplier, "PSEUDOYIELD_INFLUENCE"));
        break;
    }
    case 0x7530bd65u: { // Gold purchases
        const auto* upkeep = player->active_upkeep();
        const auto* treasury = player->GetTreasury();
        if (!upkeep || !treasury) return false;
        const auto balance = FixedPoint::FromRaw(treasury->GetGoldBalance()) * FixedPoint{0.5f};
        const auto income = FixedPoint::FromRaw(treasury->GetGoldYield(upkeep->gold)) * FixedPoint{0.5f};
        purchases(balance * multiplier, income * multiplier);
        break;
    }
    }
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20dea70
AdjustGreatPersonBonusEffect::GpBonusData::GpBonusData() = default;

// Linux XP2 RVA 0x20e1670
AdjustGreatPersonBonusEffect::GpBonusData::~GpBonusData() = default;

} // namespace GameCore::AI
