#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class CommemorationTypeMinimumGameEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::CommemorationTypeMinimumGameEraReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228bab0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bac0
    static void AssignProperty(GameCore::Definition::CommemorationType * commemorationType, const GameCore::Definition::Era * minimumGameEraReference);
};

} // namespace xp2::GameCore::Definition
