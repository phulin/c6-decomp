#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticActionValidStatesPropertyBuilder : public CollectionPropertyBuilder<DiplomaticActionValidStatesPropertyBuilder, DiplomaticStateReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, GameCore::Definition::DiplomaticStateReferenceCollection && validStates);
};

} // namespace GameCore::Definition
