#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitCaptureCollectionPropertyBuilder : public CollectionPropertyBuilder<UnitCaptureCollectionPropertyBuilder, UnitCaptureReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitCaptureReferenceCollection && captureCollection);
};

} // namespace GameCore::Definition
