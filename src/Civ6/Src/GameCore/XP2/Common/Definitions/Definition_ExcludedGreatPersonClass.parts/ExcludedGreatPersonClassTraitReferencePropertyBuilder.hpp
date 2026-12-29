#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class ExcludedGreatPersonClass; }
namespace GameCore::Definition { class Trait; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class ExcludedGreatPersonClassTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ExcludedGreatPersonClassTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22928a0
    static const char * GetPropertySql();
    // XP2 declaration 0x22928e0
    static void AssignProperty(GameCore::Definition::ExcludedGreatPersonClass * excludedGreatPersonClass, const GameCore::Definition::Trait * traitReference);
};

} // namespace GameCore::Definition
