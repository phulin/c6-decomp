#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class DiplomaticAction; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bbd0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bc00
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Civic * initiatorObsoleteCivicReference);
};

} // namespace GameCore::Definition
