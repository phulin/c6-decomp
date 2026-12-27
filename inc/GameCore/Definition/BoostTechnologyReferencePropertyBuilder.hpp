#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Boost; }
namespace GameCore::Definition { class Technology; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BoostTechnologyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostTechnologyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22844d0
    static const char * GetPropertySql();
    // XP2 declaration 0x22844e0
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Technology * technologyReference);
};

} // namespace GameCore::Definition
