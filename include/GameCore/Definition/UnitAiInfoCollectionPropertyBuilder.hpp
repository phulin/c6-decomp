#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitAiInfoCollectionPropertyBuilder : public CollectionPropertyBuilder<UnitAiInfoCollectionPropertyBuilder, UnitAiInfoReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitAiInfoReferenceCollection && aiInfoCollection);
};

} // namespace GameCore::Definition
