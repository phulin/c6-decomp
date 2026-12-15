#pragma once

#include "AmountEffectFixture.hpp"
#include "GameCore/City/Districts.hpp"

namespace Simulation::Test {

struct DistrictAmountFixture {
    DistrictConstruction::World world;
    DistrictConstruction::Placed site;
    Modifiers::Events::Objects objects;
    GameEffects::Instance effects{objects.pool};
    std::shared_ptr<GameEffects::SimpleModifierDefinition> definition =
        std::make_shared<GameEffects::SimpleModifierDefinition>();
    Modifiers::Object owner = std::make_shared<GameEffects::Objects::ModifierObject>(81);
    GameEffects::EffectParameters params{effects, std::make_shared<Modifiers::DefinitionRef>(definition), owner};
    Modifiers::Object subject;

    explicit DistrictAmountFixture(ConstructionFixture& f)
        : world{f.world, {}}, site(f.yields, *f.p, 0, &world), objects{f.cities, f.yields, [this](GameCore::Player::ComponentID key) {
            return key == site.work.GetComponentID(objects.plots) ? &site.instance : nullptr;
        }} {
        f.game.player_to_index[0] = f.game.player_to_id[0] = f.game.players[0].id = 0;
        f.processor.players[0].valid = true;
        site.work.SetLocation(f.map, f.p->location.x, f.p->location.y);
        site.work.SetCity(f.city);
        site.work.SetType(1);
        site.work.id = 0x10000;
        site.state.complete = true;
        subject = objects.MakeObject(&site.instance);
    }

    bool& Dirty(std::string_view field) {
        auto& variables = site.instance.GetAutoArchive().variables;
        auto entry = std::ranges::find(variables, field, &FAutoArchive::Variable::name);
        if (entry == variables.end()) throw std::runtime_error("missing district archive field");
        return entry->dirty;
    }
};

} // namespace Simulation::Test
