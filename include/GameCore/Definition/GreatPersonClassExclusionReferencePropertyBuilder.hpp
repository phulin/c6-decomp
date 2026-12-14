#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatPersonClassExclusionReferencePropertyBuilder : public CollectionPropertyBuilder<GreatPersonClassExclusionReferencePropertyBuilder, ExcludedGreatPersonClassReferenceCollection> {
public:
    // XP2 declaration 0x2295b90
    static const char * GetPropertySql();
    // XP2 declaration 0x2295c20
    static void AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, GameCore::Definition::ExcludedGreatPersonClassReferenceCollection && exclusionReference);
};

} // namespace GameCore::Definition
