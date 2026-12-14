#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class AgendaTraitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::AgendaTraitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>">> {
public:
    // XP2 declaration 0x2282960
    static const char * GetPropertySql();
    // XP2 declaration 0x22829f0
    static void AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::TraitReferenceCollection && traitCollection);
};

} // namespace xp2::GameCore::Definition
