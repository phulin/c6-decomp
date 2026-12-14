#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GovernorReplaceReplacementGovernorReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::GovernorReplaceReplacementGovernorReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2295b10
    static const char * GetPropertySql();
    // XP2 declaration 0x2295b20
    static void AssignProperty(GameCore::Definition::GovernorReplace * governorReplace, const GameCore::Definition::Governor * replacementGovernorReference);
};

} // namespace GameCore::Definition
