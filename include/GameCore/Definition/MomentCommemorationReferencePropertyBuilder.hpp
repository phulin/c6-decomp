#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class MomentCommemorationReferencePropertyBuilder : public ScalerPropertyBuilder<MomentCommemorationReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299d00
    static const char * GetPropertySql();
    // XP2 declaration 0x2299d40
    static void AssignProperty(GameCore::Definition::Moment * moment, const GameCore::Definition::CommemorationType * commemorationReference);
};

} // namespace GameCore::Definition
