#pragma once

#include "YieldEffectFixture.hpp"
#include "GameCore/Definition/Collections.hpp"

namespace Simulation::Test {

template<class Row, class Rows>
void AddTourismRow(const Rows& definitions, void (Row::*set)(const char*), const char* type, int index) {
    auto row = std::make_unique<Row>();
    (row.get()->*set)(type);
    row->SetCollectionIndex(index);
    const_cast<Rows&>(definitions).push_back(std::move(row));
}

template<class Effect>
GameEffects::ModifierEffectReference CreateTourismEffect(auto& fixture, Modifiers::ModifierArguments args) {
    fixture.definition->arguments = std::move(args);
    GameEffects::Factories::EffectFactory<Effect> factory;
    const auto count = fixture.owner.use_count();
    auto result = factory.Create(fixture.params);
    fixture.definition->arguments.clear();
    if (!result || result->Apply(fixture.owner, 0) || result->Remove(fixture.owner, 0) ||
        !factory.GetSupportsRemove())
        throw std::runtime_error(Effect::GetTypeName());
    if (count != fixture.owner.use_count()) throw std::runtime_error("effect retained invalid subject");
    return result;
}

} // namespace Simulation::Test
