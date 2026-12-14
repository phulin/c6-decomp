#include "GameEffects/Effects/AdjustAccumulatingBonus.hpp"

#include "effect_owner_fixture.hpp"

void CheckAdjustAccumulatingBonus() {
    OwnerFixture f;
    f.game.player_to_index[0] = f.game.player_to_id[0] = 0;
    ResourceClimate fuel;
    climate::Manager climate{fuel, &f.yields};
    modifiers::WorldBindings bindings{f.b, climate};
    auto def = std::make_shared<modifiers::SimpleModifierDefinition>();
    GameEffects::Effects::AdjustAccumulatingBonus effect(bindings);
    check(effect.Initialize(def) && effect.m_iIncrement == 10 && effect.m_iInterval == 10 &&
          std::uint32_t(effect.m_eBonus) == 0xc819e0a3u, "accumulating defaults");
    def->arguments = {{"Increment", "2.5"}, {"Interval", "4"}, {"BonusType", "BONUS_TEST"}};
    check(effect.Initialize(def) && effect.m_iIncrement == 2 && effect.m_iInterval == 4 &&
          std::uint32_t(effect.m_eBonus) == init::MakeHash("BONUS_TEST"), "accumulating arguments");
    check(effect.Apply(f.game.players[0]) && effect.Remove(f.game.players[0]), "player no-op");
}
