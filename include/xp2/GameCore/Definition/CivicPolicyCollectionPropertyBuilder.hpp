#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class CivicPolicyCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::CivicPolicyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>">> {
public:
    // XP2 declaration 0x2288ba0
    static const char * GetPropertySql();
    // XP2 declaration 0x2288be0
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::PolicyReferenceCollection && policyCollection);
};

} // namespace xp2::GameCore::Definition
