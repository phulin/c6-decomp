#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class CommemorationType; }
namespace GameCore::Definition { class Era; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class CommemorationTypeMinimumGameEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CommemorationTypeMinimumGameEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bab0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bac0
    static void AssignProperty(GameCore::Definition::CommemorationType * commemorationType, const GameCore::Definition::Era * minimumGameEraReference);
};

} // namespace GameCore::Definition
