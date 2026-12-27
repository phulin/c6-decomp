#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class CommemorationType; }
namespace GameCore::Definition { class Era; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class CommemorationTypeMaximumGameEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CommemorationTypeMaximumGameEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228ba80
    static const char * GetPropertySql();
    // XP2 declaration 0x228ba90
    static void AssignProperty(GameCore::Definition::CommemorationType * commemorationType, const GameCore::Definition::Era * maximumGameEraReference);
};

} // namespace GameCore::Definition
