#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class ImprovementPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ImprovementPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2297740
    static const char * GetPropertySql();
    // XP2 declaration 0x2297750
    static void AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
