#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class DiplomaticAction; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bbd0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bc00
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Civic * initiatorObsoleteCivicReference);
};

} // namespace GameCore::Definition
