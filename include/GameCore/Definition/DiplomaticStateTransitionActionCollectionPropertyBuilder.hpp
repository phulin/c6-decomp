#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticStateTransitionActionCollectionPropertyBuilder : public CollectionPropertyBuilder<DiplomaticStateTransitionActionCollectionPropertyBuilder, DiplomaticStateActionReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::DiplomaticState * diplomaticState, GameCore::Definition::DiplomaticStateActionReferenceCollection && transitionActionCollection);
};

} // namespace GameCore::Definition
