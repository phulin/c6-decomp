#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictAppealHousingChangeReferencePropertyBuilder : public CollectionPropertyBuilder<DistrictAppealHousingChangeReferencePropertyBuilder, AppealHousingChangeReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::AppealHousingChangeReferenceCollection && appealHousingChangeReference);
};

} // namespace GameCore::Definition
