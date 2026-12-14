#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictReplacesCollectionPropertyBuilder : public CollectionPropertyBuilder<DistrictReplacesCollectionPropertyBuilder, DistrictReplaceReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::DistrictReplaceReferenceCollection && replacesCollection);
};

} // namespace GameCore::Definition
