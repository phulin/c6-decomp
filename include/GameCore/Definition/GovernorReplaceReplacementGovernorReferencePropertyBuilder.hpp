#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GovernorReplaceReplacementGovernorReferencePropertyBuilder : public ScalerPropertyBuilder<GovernorReplaceReplacementGovernorReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::GovernorReplace * governorReplace, const GameCore::Definition::Governor * replacementGovernorReference);
};

} // namespace GameCore::Definition
