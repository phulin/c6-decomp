#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class District_CitizenGreatPersonPoint; }
namespace GameCore::Definition { class GreatPersonClass; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228fb00
    static const char * GetPropertySql();
    // XP2 declaration 0x228fb10
    static void AssignProperty(GameCore::Definition::District_CitizenGreatPersonPoint * district_CitizenGreatPersonPoint, const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
};

} // namespace GameCore::Definition
