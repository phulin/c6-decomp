#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticStateActionDiplomaticActionReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DiplomaticStateActionDiplomaticActionReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228c940
    static const char * GetPropertySql();
    // XP2 declaration 0x228c970
    static void AssignProperty(GameCore::Definition::DiplomaticStateAction * diplomaticStateAction, const GameCore::Definition::DiplomaticAction * diplomaticActionReference);
};

} // namespace xp2::GameCore::Definition
