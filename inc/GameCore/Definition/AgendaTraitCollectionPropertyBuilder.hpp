#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Agenda; }
namespace GameCore::Definition { class Trait; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/TraitReferenceCollection.hpp"

namespace GameCore::Definition {

class AgendaTraitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaTraitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait> > {
public:
    // XP2 declaration 0x2282960
    static const char * GetPropertySql();
    // XP2 declaration 0x22829f0
    static void AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::TraitReferenceCollection && traitCollection);
};

} // namespace GameCore::Definition
