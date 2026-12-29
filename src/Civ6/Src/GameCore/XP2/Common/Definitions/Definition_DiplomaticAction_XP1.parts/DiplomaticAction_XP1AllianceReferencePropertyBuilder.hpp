#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Alliance; }
namespace GameCore::Definition { class DiplomaticAction_XP1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class DiplomaticAction_XP1AllianceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticAction_XP1AllianceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228c060
    static const char * GetPropertySql();
    // XP2 declaration 0x228c0a0
    static void AssignProperty(GameCore::Definition::DiplomaticAction_XP1 * diplomaticAction_XP1, const GameCore::Definition::Alliance * allianceReference);
};

} // namespace GameCore::Definition
