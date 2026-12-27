#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class ExcludedGreatPersonClass; }
namespace GameCore::Definition { class GreatPersonClass; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/ExcludedGreatPersonClassReferenceCollection.hpp"

namespace GameCore::Definition {

class GreatPersonClassExclusionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GreatPersonClassExclusionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedGreatPersonClass> > {
public:
    // XP2 declaration 0x2295b90
    static const char * GetPropertySql();
    // XP2 declaration 0x2295c20
    static void AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, GameCore::Definition::ExcludedGreatPersonClassReferenceCollection && exclusionReference);
};

} // namespace GameCore::Definition
