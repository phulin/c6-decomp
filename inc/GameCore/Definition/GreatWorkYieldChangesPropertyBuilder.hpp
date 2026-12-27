#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GreatWork; }
namespace GameCore::Definition { class GreatWork_YieldChange; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/GreatWork_YieldChangeReferenceCollection.hpp"

namespace GameCore::Definition {

class GreatWorkYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GreatWorkYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange> > {
public:
    // XP2 declaration 0x2296500
    static const char * GetPropertySql();
    // XP2 declaration 0x2296590
    static void AssignProperty(GameCore::Definition::GreatWork * greatWork, GameCore::Definition::GreatWork_YieldChangeReferenceCollection && yieldChanges);
};

} // namespace GameCore::Definition
