#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivicPolicyCollectionPropertyBuilder : public CollectionPropertyBuilder<CivicPolicyCollectionPropertyBuilder, PolicyReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::PolicyReferenceCollection && policyCollection);
};

} // namespace GameCore::Definition
