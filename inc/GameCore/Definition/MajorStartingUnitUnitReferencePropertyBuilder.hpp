#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class MajorStartingUnit; }
namespace GameCore::Definition { class Unit; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class MajorStartingUnitUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MajorStartingUnitUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299850
    static const char * GetPropertySql();
    // XP2 declaration 0x2299860
    static void AssignProperty(GameCore::Definition::MajorStartingUnit * majorStartingUnit, const GameCore::Definition::Unit * unitReference);
};

} // namespace GameCore::Definition
