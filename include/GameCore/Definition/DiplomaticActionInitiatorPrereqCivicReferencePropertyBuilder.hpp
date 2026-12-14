#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder : public ScalerPropertyBuilder<DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Civic * initiatorPrereqCivicReference);
};

} // namespace GameCore::Definition
