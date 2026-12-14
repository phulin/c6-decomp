#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DistrictGreatPersonPointsReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::DistrictGreatPersonPointsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_GreatPersonPoint>">> {
public:
    // XP2 declaration 0x228e720
    static const char * GetPropertySql();
    // XP2 declaration 0x228e7b0
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_GreatPersonPointReferenceCollection && greatPersonPointsReference);
};

} // namespace xp2::GameCore::Definition
