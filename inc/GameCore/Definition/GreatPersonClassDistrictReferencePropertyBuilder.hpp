#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class GreatPersonClass; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatPersonClassDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonClassDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2295b40
    static const char * GetPropertySql();
    // XP2 declaration 0x2295b70
    static void AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, const GameCore::Definition::District * districtReference);
};

} // namespace GameCore::Definition
