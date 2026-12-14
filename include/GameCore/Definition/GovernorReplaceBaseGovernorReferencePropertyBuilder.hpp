#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GovernorReplaceBaseGovernorReferencePropertyBuilder : public ScalerPropertyBuilder<GovernorReplaceBaseGovernorReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::GovernorReplace * governorReplace, const GameCore::Definition::Governor * baseGovernorReference);
};

} // namespace GameCore::Definition
