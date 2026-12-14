#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class YieldResourceChange_RefsPropertyBuilder : public CollectionPropertyBuilder<YieldResourceChange_RefsPropertyBuilder, Resource_YieldChangeReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Resource_YieldChangeReferenceCollection && resourceChange_Refs);
};

} // namespace GameCore::Definition
