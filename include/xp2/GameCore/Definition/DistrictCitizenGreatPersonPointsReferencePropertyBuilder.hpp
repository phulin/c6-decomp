#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DistrictCitizenGreatPersonPointsReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::DistrictCitizenGreatPersonPointsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenGreatPersonPoint>">> {
public:
    // XP2 declaration 0x228dca0
    static const char * GetPropertySql();
    // XP2 declaration 0x228dd30
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_CitizenGreatPersonPointReferenceCollection && citizenGreatPersonPointsReference);
};

} // namespace xp2::GameCore::Definition
