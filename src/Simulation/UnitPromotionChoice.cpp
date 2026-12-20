#include "Simulation/UnitPromotionChoice.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/AI/GlobalAi.hpp"

#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"

namespace Simulation {

GameCore::UnitPromotionTypes ChooseUnitPromotion(GameCore::Player::Instance& player, GameCore::Unit::Instance& unit,
                                                 std::optional<int> teamHorizon) {
    using namespace GameCore;
    using namespace GameCore::AI;
    auto* game = Context::Globals::GetGame();
    if (!game || !game->effects || !game->global_ai || !Context::Globals::GetContext() ||
        !Context::Globals::GetDefinitions() || !Context::Globals::GetGameplayDatabase() ||
        !player.grand_strategic_ai)
        throw std::logic_error("promotion planning needs the active AI and gameplay catalog");
    auto& database = game->effects->GetDatabaseUtility();
    const auto* sql = GameEffects::DatabaseUtility::GetUnitPromotionModifiersSql();
    const auto& xp = unit.GetExperience();
    FixedPoint best{0};
    UnitPromotionTypes choice{-1};
    const auto discount = player.GetGrandStrategicAI().GetPlayerDiscount();
    for (const auto& row : Definitions::GetUnitPromotionDefinitions()) {
        const auto type = UnitPromotionTypes(row->GetCollectionIndex());
        if (!xp.CanEarnPromotion(type, false)) continue;
        const auto definitions = database.GetModifierDefinitions(sql, row->GetUnitPromotionType());
        ValueManager::ModList mods;
        mods.reserve(definitions.size());
        for (const auto& definition : definitions) {
            auto& analyzer = mods.emplace_back();
            game->GetGlobalAi().GetEffectAnalyzer().InitializeModifierAnalysis(
                std::make_shared<Simulation::Modifiers::DefinitionRef>(definition), analyzer);
        }
        const auto horizon = teamHorizon ? *teamHorizon : game->GetGlobalAi().GetHorizon(ValueHorizon::SHORT);
        const auto value = ValueManager::Value(type, discount, 0, horizon, unit, &mods);
        if (value > best) {
            best = value;
            choice = type;
        }
    }
    return choice;
}

} // namespace Simulation
