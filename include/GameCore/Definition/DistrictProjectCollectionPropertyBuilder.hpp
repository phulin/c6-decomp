#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictProjectCollectionPropertyBuilder : public CollectionPropertyBuilder<DistrictProjectCollectionPropertyBuilder, ProjectReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::ProjectReferenceCollection && projectCollection);
};

} // namespace GameCore::Definition
