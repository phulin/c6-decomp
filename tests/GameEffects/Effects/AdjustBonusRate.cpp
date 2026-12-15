#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/Effects/AdjustBonusRate.hpp"

#include "EffectOwnerFixture.hpp"

void CheckAdjustBonusRate() {
    OwnerFixture f;
    f.game.player_to_index[0] = f.game.player_to_id[0] = 0;
    ResourceClimate fuel;
    GameCore::Game::Climate::Manager climate{fuel, &f.yields};
    Simulation::Modifiers::WorldBindings bindings{f.b, climate};
    auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
    GameEffects::Effects::AdjustBonusRate effect(bindings);
    check(effect.Initialize(def) && effect.m_iBonusRate == 0 &&
          std::uint32_t(effect.m_eBonus) == UINT32_MAX, "bonus rate defaults");
    def->arguments = {{"BonusRate", "-2.5"}, {"BonusType", "BONUS_TEST"}};
    check(effect.Initialize(def) && effect.m_iBonusRate == -3 &&
          std::uint32_t(effect.m_eBonus) == GameCore::Utilities::MakeHash("BONUS_TEST"), "signed Q8 rate");
    check(effect.Apply(f.game.players[0]) && effect.Remove(f.game.players[0]), "player no-op");
}
