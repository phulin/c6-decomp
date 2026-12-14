#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class CivicBoostCollectionRefPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::CivicBoostCollectionRefPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>">> {
public:
    // XP2 declaration 0x2287d30
    static const char * GetPropertySql();
    // XP2 declaration 0x2287de0
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::BoostReferenceCollection && boostCollectionRef);
};

} // namespace xp2::GameCore::Definition
