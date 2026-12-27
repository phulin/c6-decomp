#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class MajorStartingUnit; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/MajorStartingUnitReferenceCollection.hpp"

namespace GameCore::Definition {

class EraMajorStartingUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraMajorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit> > {
public:
    // XP2 declaration 0x22912f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2291380
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::MajorStartingUnitReferenceCollection && majorStartingUnitCollection);
};

} // namespace GameCore::Definition
