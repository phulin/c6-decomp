#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatPersonClassExclusionReferencePropertyBuilder : public CollectionPropertyBuilder<GreatPersonClassExclusionReferencePropertyBuilder, ExcludedGreatPersonClassReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, GameCore::Definition::ExcludedGreatPersonClassReferenceCollection && exclusionReference);
};

} // namespace GameCore::Definition
