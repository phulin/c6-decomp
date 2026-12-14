#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ImprovementValidResourcesPropertyBuilder : public CollectionPropertyBuilder<ImprovementValidResourcesPropertyBuilder, Improvement_ValidResourceReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_ValidResourceReferenceCollection && validResources);
};

} // namespace GameCore::Definition
