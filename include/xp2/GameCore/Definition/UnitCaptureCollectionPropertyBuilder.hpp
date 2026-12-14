#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitCaptureCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::UnitCaptureCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>">> {
public:
    // XP2 declaration 0x2323f90
    static const char * GetPropertySql();
    // XP2 declaration 0x2324020
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitCaptureReferenceCollection && captureCollection);
};

} // namespace xp2::GameCore::Definition
