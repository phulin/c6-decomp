#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DistrictAppealHousingChangeReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::DistrictAppealHousingChangeReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AppealHousingChange>">> {
public:
    // XP2 declaration 0x228d8f0
    static const char * GetPropertySql();
    // XP2 declaration 0x228d980
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::AppealHousingChangeReferenceCollection && appealHousingChangeReference);
};

} // namespace xp2::GameCore::Definition
