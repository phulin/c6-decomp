#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class CommemorationType; }
namespace GameCore::Definition { class Era; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class CommemorationTypeMaximumGameEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CommemorationTypeMaximumGameEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228ba80
    static const char * GetPropertySql();
    // XP2 declaration 0x228ba90
    static void AssignProperty(GameCore::Definition::CommemorationType * commemorationType, const GameCore::Definition::Era * maximumGameEraReference);
};

} // namespace GameCore::Definition
