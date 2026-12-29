#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class DiplomaticAction; }
namespace GameCore::Definition { class DiplomaticStateAction; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class DiplomaticStateActionDiplomaticActionReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStateActionDiplomaticActionReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228c940
    static const char * GetPropertySql();
    // XP2 declaration 0x228c970
    static void AssignProperty(GameCore::Definition::DiplomaticStateAction * diplomaticStateAction, const GameCore::Definition::DiplomaticAction * diplomaticActionReference);
};

} // namespace GameCore::Definition
