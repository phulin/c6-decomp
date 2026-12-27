#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class CommemorationType; }
namespace GameCore::Definition { class Era; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class CommemorationTypeMinimumGameEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CommemorationTypeMinimumGameEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bab0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bac0
    static void AssignProperty(GameCore::Definition::CommemorationType * commemorationType, const GameCore::Definition::Era * minimumGameEraReference);
};

} // namespace GameCore::Definition
