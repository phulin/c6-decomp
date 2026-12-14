#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class AgendaTraitCollectionPropertyBuilder : public CollectionPropertyBuilder<AgendaTraitCollectionPropertyBuilder, TraitReferenceCollection> {
public:
    // XP2 declaration 0x2282960
    static const char * GetPropertySql();
    // XP2 declaration 0x22829f0
    static void AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::TraitReferenceCollection && traitCollection);
};

} // namespace GameCore::Definition
