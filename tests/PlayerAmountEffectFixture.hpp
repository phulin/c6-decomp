#pragma once

#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "AmountEffectFixture.hpp"
#include "GameCore/Quests/Upkeep.hpp"

namespace Simulation::Test {

struct PlayerAmountFixture : CityProductionFixture {
    GameCore::Player::Influence influence;
    GameCore::Player::Resources resources{Economic{100}, {}};
    PlayerUpkeep upkeep;
    GameEffects::ModifierObjectReference recipient;

    explicit PlayerAmountFixture(GameCore::Player::Influence* envoys = nullptr,
                                 GameCore::Player::Resources* stock = nullptr)
        : upkeep{techs, roster.grants.techs, roster.grants.treasury, culture,
                 roster.grants.culture, envoys ? *envoys : influence, stock ? *stock : resources} {
        game.players[0].id = 0;
        roster.manager.upkeep = &upkeep;
        recipient = std::make_shared<GameEffects::Objects::Player>(objects, game.GetPlayer(0), 0, 0);
    }
};

// Attach the effect to the same player that owns a unit test's live grant roster.
struct GrantAmountFixture {
    CityTransfer::World transfers;
    CityTransfer::Player player{transfers, 0};
    CityTransfer::Roster roster{player};
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields yields;
    Modifiers::Events::Objects objects{transfers.cities, yields, {}};
    GameEffects::Instance effects{objects.pool};
    std::shared_ptr<GameEffects::SimpleModifierDefinition> definition =
        std::make_shared<GameEffects::SimpleModifierDefinition>();
    std::shared_ptr<Modifiers::DefinitionRef> ref = std::make_shared<Modifiers::DefinitionRef>(definition);
    GameEffects::ModifierObjectReference owner = std::make_shared<GameEffects::Objects::ModifierObject>(81);
    GameEffects::EffectParameters params{effects, ref, owner};
    GameEffects::ModifierObjectReference recipient;

    template<class Fixture>
    explicit GrantAmountFixture(Fixture& f) : GrantAmountFixture(f, f.cities) {}

    template<class Fixture>
    GrantAmountFixture(Fixture& f, GameCore::City::Placement& cities) : transfers{cities}, yields{f.map, defs} {
        f.game.player_to_index[0] = f.game.player_to_id[0] = 0;
        f.processor.players[0].valid = true;
        f.game.players[0].id = 0;
        recipient = std::make_shared<GameEffects::Objects::Player>(objects, f.game.GetPlayer(0), 0, 0);
    }
};

} // namespace Simulation::Test
