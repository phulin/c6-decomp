#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictMutuallyExclusiveDistrictReferencePropertyBuilder : public CollectionPropertyBuilder<DistrictMutuallyExclusiveDistrictReferencePropertyBuilder, MutuallyExclusiveDistrictReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::MutuallyExclusiveDistrictReferenceCollection && mutuallyExclusiveDistrictReference);
};

} // namespace GameCore::Definition
