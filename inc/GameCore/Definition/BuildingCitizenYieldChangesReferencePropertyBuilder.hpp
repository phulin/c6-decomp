#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Building_CitizenYieldChange; }

#include "GameCore/Definition/Building_CitizenYieldChangeReferenceCollection.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

class BuildingCitizenYieldChangesReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingCitizenYieldChangesReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_CitizenYieldChange> > {
public:
    // XP2 declaration 0x2284660
    static const char * GetPropertySql();
    // XP2 declaration 0x22846f0
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference);
};

} // namespace GameCore::Definition
