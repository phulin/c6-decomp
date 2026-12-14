#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticStateTransitionsOutPropertyBuilder : public CollectionPropertyBuilder<DiplomaticStateTransitionsOutPropertyBuilder, DiplomaticStateTransitionReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::DiplomaticState * diplomaticState, GameCore::Definition::DiplomaticStateTransitionReferenceCollection && transitionsOut);
};

} // namespace GameCore::Definition
