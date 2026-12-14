#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class TechnologyPolicyCollectionPropertyBuilder : public CollectionPropertyBuilder<TechnologyPolicyCollectionPropertyBuilder, PolicyReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::PolicyReferenceCollection && policyCollection);
};

} // namespace GameCore::Definition
