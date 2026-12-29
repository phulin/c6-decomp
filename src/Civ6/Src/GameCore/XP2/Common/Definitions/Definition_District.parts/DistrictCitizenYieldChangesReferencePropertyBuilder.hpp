#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class District_CitizenYieldChange; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class DistrictCitizenYieldChangesReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictCitizenYieldChangesReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenYieldChange> > {
public:
    // XP2 declaration 0x228e020
    static const char * GetPropertySql();
    // XP2 declaration 0x228e0b0
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference);
};

} // namespace GameCore::Definition
