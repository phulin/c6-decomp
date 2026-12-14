#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class MomentCommemorationReferencePropertyBuilder : public ScalerPropertyBuilder<MomentCommemorationReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Moment * moment, const GameCore::Definition::CommemorationType * commemorationReference);
};

} // namespace GameCore::Definition
