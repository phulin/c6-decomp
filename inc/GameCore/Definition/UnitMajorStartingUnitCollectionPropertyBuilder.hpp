#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class MajorStartingUnit; }
namespace GameCore::Definition { class Unit; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/MajorStartingUnitReferenceCollection.hpp"

namespace GameCore::Definition {

class UnitMajorStartingUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitMajorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit> > {
public:
    // XP2 declaration 0x2324310
    static const char * GetPropertySql();
    // XP2 declaration 0x2324320
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::MajorStartingUnitReferenceCollection && majorStartingUnitCollection);
};

} // namespace GameCore::Definition
