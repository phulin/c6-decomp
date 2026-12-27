#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Unit; }
namespace GameCore::Definition { class UnitReplace; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitReplaceBaseUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitReplaceBaseUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23256a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23256b0
    static void AssignProperty(GameCore::Definition::UnitReplace * unitReplace, const GameCore::Definition::Unit * baseUnitReference);
};

} // namespace GameCore::Definition
