#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class GovernorReplaceBaseGovernorReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::GovernorReplaceBaseGovernorReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2295ab0
    static const char * GetPropertySql();
    // XP2 declaration 0x2295af0
    static void AssignProperty(GameCore::Definition::GovernorReplace * governorReplace, const GameCore::Definition::Governor * baseGovernorReference);
};

} // namespace xp2::GameCore::Definition
