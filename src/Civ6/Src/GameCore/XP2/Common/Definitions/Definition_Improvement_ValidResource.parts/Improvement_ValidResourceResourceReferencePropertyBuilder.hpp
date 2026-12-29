#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Improvement_ValidResource; }
namespace GameCore::Definition { class Resource; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Improvement_ValidResourceResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidResourceResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298ea0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298eb0
    static void AssignProperty(GameCore::Definition::Improvement_ValidResource * improvement_ValidResource, const GameCore::Definition::Resource * resourceReference);
};

} // namespace GameCore::Definition
