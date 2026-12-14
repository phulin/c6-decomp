#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ResourceStrategicUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::ResourceStrategicUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>">> {
public:
    // XP2 declaration 0x231fd10
    static const char * GetPropertySql();
    // XP2 declaration 0x231fd20
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::UnitReferenceCollection && strategicUnitCollection);
};

} // namespace xp2::GameCore::Definition
