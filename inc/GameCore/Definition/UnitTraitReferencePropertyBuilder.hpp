#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Trait; }
namespace GameCore::Definition { class Unit; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324900
    static const char * GetPropertySql();
    // XP2 declaration 0x2324910
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Trait * traitReference);
};

} // namespace GameCore::Definition
