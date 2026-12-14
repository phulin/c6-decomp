#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitCaptureCollectionPropertyBuilder : public CollectionPropertyBuilder<UnitCaptureCollectionPropertyBuilder, UnitCaptureReferenceCollection> {
public:
    // XP2 declaration 0x2323f90
    static const char * GetPropertySql();
    // XP2 declaration 0x2324020
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitCaptureReferenceCollection && captureCollection);
};

} // namespace GameCore::Definition
