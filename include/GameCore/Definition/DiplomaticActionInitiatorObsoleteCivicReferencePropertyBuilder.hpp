#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder : public ScalerPropertyBuilder<DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bbd0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bc00
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Civic * initiatorObsoleteCivicReference);
};

} // namespace GameCore::Definition
