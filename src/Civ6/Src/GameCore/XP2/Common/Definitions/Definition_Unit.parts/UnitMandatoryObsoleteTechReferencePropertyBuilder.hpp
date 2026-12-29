#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Technology; }
namespace GameCore::Definition { class Unit; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class UnitMandatoryObsoleteTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitMandatoryObsoleteTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324370
    static const char * GetPropertySql();
    // XP2 declaration 0x2324380
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Technology * mandatoryObsoleteTechReference);
};

} // namespace GameCore::Definition
