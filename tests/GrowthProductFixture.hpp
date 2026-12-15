#pragma once

#include "AmountEffectFixture.hpp"

namespace Simulation::Test {

template<class Product>
GameEffects::ModifierEffectReference CreateGrowthProduct(auto& f, GameEffects::ArgumentList args) {
    f.definition->arguments = std::move(args);
    GameEffects::Factories::EffectFactory<Product> factory;
    auto product = factory.Create(f.params);
    if (!product || product->Apply(f.owner, 0) || product->Remove(f.owner, 0))
        throw std::runtime_error(Product::GetTypeName());
    return product;
}

template<class Row, class Collection>
Row& AddGrowthDefinition(const Collection& rows, int index, void (Row::*setter)(const char*), const char* name) {
    auto row = std::make_unique<Row>();
    (row.get()->*setter)(name);
    row->SetCollectionIndex(index);
    auto& result = *row;
    const_cast<Collection&>(rows).push_back(std::move(row));
    return result;
}

} // namespace Simulation::Test
