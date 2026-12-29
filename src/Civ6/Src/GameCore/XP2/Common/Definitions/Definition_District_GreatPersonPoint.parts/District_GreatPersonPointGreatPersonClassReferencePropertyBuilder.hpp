#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class District_GreatPersonPoint; }
namespace GameCore::Definition { class GreatPersonClass; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class District_GreatPersonPointGreatPersonClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_GreatPersonPointGreatPersonClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228fc00
    static const char * GetPropertySql();
    // XP2 declaration 0x228fc10
    static void AssignProperty(GameCore::Definition::District_GreatPersonPoint * district_GreatPersonPoint, const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
};

} // namespace GameCore::Definition
