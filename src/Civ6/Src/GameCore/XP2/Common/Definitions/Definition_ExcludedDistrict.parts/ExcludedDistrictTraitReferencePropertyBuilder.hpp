#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class ExcludedDistrict; }
namespace GameCore::Definition { class Trait; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class ExcludedDistrictTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ExcludedDistrictTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2292850
    static const char * GetPropertySql();
    // XP2 declaration 0x2292880
    static void AssignProperty(GameCore::Definition::ExcludedDistrict * excludedDistrict, const GameCore::Definition::Trait * traitReference);
};

} // namespace GameCore::Definition
