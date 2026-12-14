#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class TechnologyMandatoryObsoleteTechCollectionPropertyBuilder : public CollectionPropertyBuilder<TechnologyMandatoryObsoleteTechCollectionPropertyBuilder, UnitReferenceCollection> {
public:
    // XP2 declaration 0x2322310
    static const char * GetPropertySql();
    // XP2 declaration 0x2322320
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::UnitReferenceCollection && mandatoryObsoleteTechCollection);
};

} // namespace GameCore::Definition
