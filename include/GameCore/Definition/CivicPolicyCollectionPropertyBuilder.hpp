#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivicPolicyCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::CivicPolicyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>">> {
public:
    // XP2 declaration 0x2288ba0
    static const char * GetPropertySql();
    // XP2 declaration 0x2288be0
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::PolicyReferenceCollection && policyCollection);
};

} // namespace GameCore::Definition
