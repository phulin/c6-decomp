#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class UnitAiInfo; }
namespace GameCore::Definition { class UnitAiType; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitAiInfoUnitAiTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitAiInfoUnitAiTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324d20
    static const char * GetPropertySql();
    // XP2 declaration 0x2324d80
    static void AssignProperty(GameCore::Definition::UnitAiInfo * unitAiInfo, const GameCore::Definition::UnitAiType * unitAiTypeReference);
};

} // namespace GameCore::Definition
