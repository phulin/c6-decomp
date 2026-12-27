#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Technology; }
namespace GameCore::Definition { class Unit; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/UnitReferenceCollection.hpp"

namespace GameCore::Definition {

class TechnologyUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> > {
public:
    // XP2 declaration 0x2322750
    static const char * GetPropertySql();
    // XP2 declaration 0x2322760
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::UnitReferenceCollection && unitCollection);
};

} // namespace GameCore::Definition
