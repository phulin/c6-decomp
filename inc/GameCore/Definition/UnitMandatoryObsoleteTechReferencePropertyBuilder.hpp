#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Technology; }
namespace GameCore::Definition { class Unit; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitMandatoryObsoleteTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitMandatoryObsoleteTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324370
    static const char * GetPropertySql();
    // XP2 declaration 0x2324380
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Technology * mandatoryObsoleteTechReference);
};

} // namespace GameCore::Definition
