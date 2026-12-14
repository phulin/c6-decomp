#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictAppealHousingChangeReferencePropertyBuilder : public CollectionPropertyBuilder<DistrictAppealHousingChangeReferencePropertyBuilder, AppealHousingChangeReferenceCollection> {
public:
    // XP2 declaration 0x228d8f0
    static const char * GetPropertySql();
    // XP2 declaration 0x228d980
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::AppealHousingChangeReferenceCollection && appealHousingChangeReference);
};

} // namespace GameCore::Definition
