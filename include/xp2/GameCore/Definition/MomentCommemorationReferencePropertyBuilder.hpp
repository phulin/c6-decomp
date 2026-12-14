#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class MomentCommemorationReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::MomentCommemorationReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2299d00
    static const char * GetPropertySql();
    // XP2 declaration 0x2299d40
    static void AssignProperty(GameCore::Definition::Moment * moment, const GameCore::Definition::CommemorationType * commemorationReference);
};

} // namespace xp2::GameCore::Definition
