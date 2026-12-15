#pragma once

#include "PlayerAmountEffectFixture.hpp"
#include "GameCore/Definition/Collections.hpp"

namespace Simulation::Test {

template<class Row, class Collection>
void DiplomacyRow(const Collection& rows, void (Row::*set)(const char*), const char* name, unsigned index) {
    auto row = std::make_unique<Row>();
    row->SetCollectionIndex(index);
    (row.get()->*set)(name);
    const_cast<Collection&>(rows).push_back(std::move(row));
}

template<class Product>
GameEffects::ModifierEffectReference DiplomacyProduct(PlayerAmountFixture& live, GameEffects::ArgumentList args) {
    live.definition->arguments = std::move(args);
    auto effect = GameEffects::Factories::EffectFactory<Product>{}.Create(live.params);
    if (!effect || effect->Apply(live.owner, 0) || effect->Remove(live.owner, 0))
        throw std::runtime_error(Product::GetTypeName());
    live.definition->arguments.clear();
    return effect;
}

} // namespace Simulation::Test
