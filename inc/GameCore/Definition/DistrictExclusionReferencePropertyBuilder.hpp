#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class ExcludedDistrict; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/ExcludedDistrictReferenceCollection.hpp"

namespace GameCore::Definition {

class DistrictExclusionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictExclusionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedDistrict> > {
public:
    // XP2 declaration 0x228e3a0
    static const char * GetPropertySql();
    // XP2 declaration 0x228e430
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::ExcludedDistrictReferenceCollection && exclusionReference);
};

} // namespace GameCore::Definition
