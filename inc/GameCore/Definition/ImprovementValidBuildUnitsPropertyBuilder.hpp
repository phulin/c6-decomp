#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Improvement_ValidBuildUnit; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnitReferenceCollection.hpp"

namespace GameCore::Definition {

class ImprovementValidBuildUnitsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidBuildUnitsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit> > {
public:
    // XP2 declaration 0x2297ed0
    static const char * GetPropertySql();
    // XP2 declaration 0x2297f60
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection && validBuildUnits);
};

} // namespace GameCore::Definition
