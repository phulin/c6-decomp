#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class TechnologyMandatoryObsoleteTechCollectionPropertyBuilder : public CollectionPropertyBuilder<TechnologyMandatoryObsoleteTechCollectionPropertyBuilder, UnitReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::UnitReferenceCollection && mandatoryObsoleteTechCollection);
};

} // namespace GameCore::Definition
