#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Era; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class CivicEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CivicEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2288410
    static const char * GetPropertySql();
    // XP2 declaration 0x2288420
    static void AssignProperty(GameCore::Definition::Civic * civic, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
