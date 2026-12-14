#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class CommemorationTypeMaximumGameEraReferencePropertyBuilder : public ScalerPropertyBuilder<CommemorationTypeMaximumGameEraReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::CommemorationType * commemorationType, const GameCore::Definition::Era * maximumGameEraReference);
};

} // namespace GameCore::Definition
