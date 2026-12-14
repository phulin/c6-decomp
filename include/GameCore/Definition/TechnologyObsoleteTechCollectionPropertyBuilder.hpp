#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class TechnologyObsoleteTechCollectionPropertyBuilder : public CollectionPropertyBuilder<TechnologyObsoleteTechCollectionPropertyBuilder, UnitReferenceCollection> {
public:
    // XP2 declaration 0x2322340
    static const char * GetPropertySql();
    // XP2 declaration 0x2322350
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::UnitReferenceCollection && obsoleteTechCollection);
};

} // namespace GameCore::Definition
