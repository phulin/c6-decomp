#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticActionTargetPrereqCivicReferencePropertyBuilder : public ScalerPropertyBuilder<DiplomaticActionTargetPrereqCivicReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Civic * targetPrereqCivicReference);
};

} // namespace GameCore::Definition
