#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder : public ScalerPropertyBuilder<District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::District_CitizenGreatPersonPoint * district_CitizenGreatPersonPoint, const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
};

} // namespace GameCore::Definition
