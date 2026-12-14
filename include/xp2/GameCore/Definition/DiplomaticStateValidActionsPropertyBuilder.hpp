#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticStateValidActionsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::DiplomaticStateValidActionsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>">> {
public:
    // XP2 declaration 0x228c910
    static const char * GetPropertySql();
    // XP2 declaration 0x228c920
    static void AssignProperty(GameCore::Definition::DiplomaticState * diplomaticState, GameCore::Definition::DiplomaticStateActionReferenceCollection && validActions);
};

} // namespace xp2::GameCore::Definition
