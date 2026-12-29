#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class TechnologyEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TechnologyEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321f90
    static const char * GetPropertySql();
    // XP2 declaration 0x2321fa0
    static void AssignProperty(GameCore::Definition::Technology * technology, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
