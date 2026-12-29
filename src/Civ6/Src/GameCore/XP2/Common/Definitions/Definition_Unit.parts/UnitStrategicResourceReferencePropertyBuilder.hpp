#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Resource; }
namespace GameCore::Definition { class Unit; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class UnitStrategicResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitStrategicResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23248d0
    static const char * GetPropertySql();
    // XP2 declaration 0x23248e0
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Resource * strategicResourceReference);
};

} // namespace GameCore::Definition
