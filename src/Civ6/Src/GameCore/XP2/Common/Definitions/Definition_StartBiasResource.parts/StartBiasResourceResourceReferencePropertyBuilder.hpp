#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Resource; }
namespace GameCore::Definition { class StartBiasResource; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class StartBiasResourceResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasResourceResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321000
    static const char * GetPropertySql();
    // XP2 declaration 0x2321010
    static void AssignProperty(GameCore::Definition::StartBiasResource * startBiasResource, const GameCore::Definition::Resource * resourceReference);
};

} // namespace GameCore::Definition
