#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Unit; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/UnitReferenceCollection.hpp"

namespace GameCore::Definition {

class CivicUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> > {
public:
    // XP2 declaration 0x22895c0
    static const char * GetPropertySql();
    // XP2 declaration 0x22895d0
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::UnitReferenceCollection && unitCollection);
};

} // namespace GameCore::Definition
