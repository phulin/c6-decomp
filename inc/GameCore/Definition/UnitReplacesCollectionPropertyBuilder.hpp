#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Unit; }
namespace GameCore::Definition { class UnitReplace; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/UnitReplaceReferenceCollection.hpp"

namespace GameCore::Definition {

class UnitReplacesCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitReplacesCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace> > {
public:
    // XP2 declaration 0x23248a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23248b0
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitReplaceReferenceCollection && replacesCollection);
};

} // namespace GameCore::Definition
