#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Boost; }
namespace GameCore::Definition { class Resource; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class BoostResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22844a0
    static const char * GetPropertySql();
    // XP2 declaration 0x22844b0
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Resource * resourceReference);
};

} // namespace GameCore::Definition
