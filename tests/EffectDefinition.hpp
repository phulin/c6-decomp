#pragma once

#include "DefinitionContext.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Repository.hpp"

namespace Simulation::Test {

struct EffectCatalog {
    GameCore::Context::Instance* previous = GameCore::Context::Globals::GetContext();
    DefinitionContext catalog;

    explicit EffectCatalog(Initialization::Initializer& game) : catalog{game} {
        catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    }
    ~EffectCatalog() { GameCore::Context::Globals::ms_pkCurrentContext = previous; }
};

template<class Collection, class Row>
void AddEffectDefinition(const Collection& definitions, void (Row::*setter)(const char*),
                         const char* type, unsigned index) {
    auto row = std::make_unique<Row>();
    (row.get()->*setter)(type);
    row->SetCollectionIndex(index);
    const_cast<Collection&>(definitions).push_back(std::move(row));
}

} // namespace Simulation::Test
