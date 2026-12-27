#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Resource; }
namespace GameCore::Definition { class Unit; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/UnitReferenceCollection.hpp"

namespace GameCore::Definition {

class ResourceStrategicUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceStrategicUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> > {
public:
    // XP2 declaration 0x231fd10
    static const char * GetPropertySql();
    // XP2 declaration 0x231fd20
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::UnitReferenceCollection && strategicUnitCollection);
};

} // namespace GameCore::Definition
