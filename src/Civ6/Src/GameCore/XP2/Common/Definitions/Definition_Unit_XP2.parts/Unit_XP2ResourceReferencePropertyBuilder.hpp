#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Resource; }
namespace GameCore::Definition { class Unit_XP2; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Unit_XP2ResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Unit_XP2ResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23257d0
    static const char * GetPropertySql();
    // XP2 declaration 0x23257f0
    static void AssignProperty(GameCore::Definition::Unit_XP2 * unit_XP2, const GameCore::Definition::Resource * resourceReference);
};

} // namespace GameCore::Definition
