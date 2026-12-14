#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class AgendaTraitCollectionPropertyBuilder : public CollectionPropertyBuilder<AgendaTraitCollectionPropertyBuilder, TraitReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::TraitReferenceCollection && traitCollection);
};

} // namespace GameCore::Definition
