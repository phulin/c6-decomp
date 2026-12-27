#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class DiplomaticState; }
namespace GameCore::Definition { class DiplomaticStateAction; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/DiplomaticStateActionReferenceCollection.hpp"

namespace GameCore::Definition {

class DiplomaticStateValidActionsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiplomaticStateValidActionsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction> > {
public:
    // XP2 declaration 0x228c910
    static const char * GetPropertySql();
    // XP2 declaration 0x228c920
    static void AssignProperty(GameCore::Definition::DiplomaticState * diplomaticState, GameCore::Definition::DiplomaticStateActionReferenceCollection && validActions);
};

} // namespace GameCore::Definition
