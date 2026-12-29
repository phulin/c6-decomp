#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Building_XP2; }
namespace GameCore::Definition { class Resource; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287ba0
    static const char * GetPropertySql();
    // XP2 declaration 0x2287bb0
    static void AssignProperty(GameCore::Definition::Building_XP2 * building_XP2, const GameCore::Definition::Resource * resourceTypeConvertedToPowerReference);
};

} // namespace GameCore::Definition
