#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class CommemorationType; }
namespace GameCore::Definition { class DiplomaticAction_XP1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228c0c0
    static const char * GetPropertySql();
    // XP2 declaration 0x228c0d0
    static void AssignProperty(GameCore::Definition::DiplomaticAction_XP1 * diplomaticAction_XP1, const GameCore::Definition::CommemorationType * requiresGoldenAgeCommemorationTypeReference);
};

} // namespace GameCore::Definition
