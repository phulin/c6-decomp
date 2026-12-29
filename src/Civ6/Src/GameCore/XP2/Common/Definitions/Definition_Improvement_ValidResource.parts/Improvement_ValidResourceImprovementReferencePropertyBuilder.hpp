#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Improvement_ValidResource; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Improvement_ValidResourceImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidResourceImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298e50
    static const char * GetPropertySql();
    // XP2 declaration 0x2298e80
    static void AssignProperty(GameCore::Definition::Improvement_ValidResource * improvement_ValidResource, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace GameCore::Definition
