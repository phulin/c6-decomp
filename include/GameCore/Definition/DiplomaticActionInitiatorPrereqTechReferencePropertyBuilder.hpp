#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder : public ScalerPropertyBuilder<DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Technology * initiatorPrereqTechReference);
};

} // namespace GameCore::Definition
