#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class EraTechCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::EraTechCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>">> {
public:
    // XP2 declaration 0x22924d0
    static const char * GetPropertySql();
    // XP2 declaration 0x2292510
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::TechnologyReferenceCollection && techCollectionReference);
};

} // namespace GameCore::Definition
