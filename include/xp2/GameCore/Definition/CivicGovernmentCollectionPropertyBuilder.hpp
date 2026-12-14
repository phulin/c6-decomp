#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class CivicGovernmentCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::CivicGovernmentCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>">> {
public:
    // XP2 declaration 0x2288440
    static const char * GetPropertySql();
    // XP2 declaration 0x22884d0
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::GovernmentReferenceCollection && governmentCollection);
};

} // namespace xp2::GameCore::Definition
