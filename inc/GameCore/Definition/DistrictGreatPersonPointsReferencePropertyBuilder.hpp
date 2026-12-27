#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class District_GreatPersonPoint; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/District_GreatPersonPointReferenceCollection.hpp"

namespace GameCore::Definition {

class DistrictGreatPersonPointsReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictGreatPersonPointsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_GreatPersonPoint> > {
public:
    // XP2 declaration 0x228e720
    static const char * GetPropertySql();
    // XP2 declaration 0x228e7b0
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_GreatPersonPointReferenceCollection && greatPersonPointsReference);
};

} // namespace GameCore::Definition
