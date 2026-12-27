#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class Trait; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228f930
    static const char * GetPropertySql();
    // XP2 declaration 0x228f940
    static void AssignProperty(GameCore::Definition::District * district, const GameCore::Definition::Trait * traitReference);
};

} // namespace GameCore::Definition
