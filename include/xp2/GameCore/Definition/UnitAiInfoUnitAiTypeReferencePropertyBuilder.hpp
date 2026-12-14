#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitAiInfoUnitAiTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::UnitAiInfoUnitAiTypeReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2324d20
    static const char * GetPropertySql();
    // XP2 declaration 0x2324d80
    static void AssignProperty(GameCore::Definition::UnitAiInfo * unitAiInfo, const GameCore::Definition::UnitAiType * unitAiTypeReference);
};

} // namespace xp2::GameCore::Definition
