#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ResourceStrategicUnitCollectionPropertyBuilder : public CollectionPropertyBuilder<ResourceStrategicUnitCollectionPropertyBuilder, UnitReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::UnitReferenceCollection && strategicUnitCollection);
};

} // namespace GameCore::Definition
