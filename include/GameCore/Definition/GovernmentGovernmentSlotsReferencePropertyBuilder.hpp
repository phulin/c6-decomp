#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GovernmentGovernmentSlotsReferencePropertyBuilder : public CollectionPropertyBuilder<GovernmentGovernmentSlotsReferencePropertyBuilder, Government_SlotCountReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Government * government, GameCore::Definition::Government_SlotCountReferenceCollection && governmentSlotsReference);
};

} // namespace GameCore::Definition
