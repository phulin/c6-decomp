#include "GameCore/City/ProductionItem.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameEffects/Effects/AdjustActiveBuildingProduction.hpp"

#include "EffectOwnerFixture.hpp"

void CheckAdjustActiveBuildingProduction() {
    OwnerFixture f;
    f.game.player_to_index[0] = f.game.player_to_id[0] = 0;
    ResourceClimate fuel;
    GameCore::Game::Climate::Manager climate{fuel, &f.yields};
    Simulation::Modifiers::WorldBindings bindings{f.b, climate};
    auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
    GameEffects::Effects::AdjustActiveBuildingProduction effect(bindings);
    GameCore::Definition::Building_XP2 monument;
    monument.SetBuildingType("BUILDING_MONUMENT");
    monument.SetCollectionIndex(1);
    bindings.buildings = {&monument, 1};
    def->arguments = {{"Amount", "25.5"}, {"BuildingType", "BUILDING_MONUMENT"}};
    auto& queue = f.city.queue;
    queue.building_multipliers_q8 = {256, 256};
    queue.entries = {{ProductionItem{ProductionKind::building, 0}}};
    check(effect.Initialize(def) && effect.Apply(f.city) && queue.building_multipliers_q8[1] == 256,
          "inactive building does not gain production");
    queue.entries = {{ProductionItem{ProductionKind::building, 1}}};
    check(effect.Apply(f.city) && queue.building_multipliers_q8[1] == 320, "active building percent");
    queue.entries.clear();
    check(effect.Remove(f.city) && queue.building_multipliers_q8[1] == 256 &&
          effect.Remove(f.city) && queue.building_multipliers_q8[1] == 192, "unconditional removal");
}
