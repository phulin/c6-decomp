#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticStateValidActionsPropertyBuilder : public CollectionPropertyBuilder<DiplomaticStateValidActionsPropertyBuilder, DiplomaticStateActionReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::DiplomaticState * diplomaticState, GameCore::Definition::DiplomaticStateActionReferenceCollection && validActions);
};

} // namespace GameCore::Definition
