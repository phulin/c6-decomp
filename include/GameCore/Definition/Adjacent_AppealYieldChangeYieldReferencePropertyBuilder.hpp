#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Adjacent_AppealYieldChangeYieldReferencePropertyBuilder : public ScalerPropertyBuilder<Adjacent_AppealYieldChangeYieldReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Adjacent_AppealYieldChange * adjacent_AppealYieldChange, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
