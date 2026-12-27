#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Project; }
namespace GameCore::Definition { class Project_YieldConversion; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/Project_YieldConversionReferenceCollection.hpp"

namespace GameCore::Definition {

class ProjectYieldConversionsCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ProjectYieldConversionsCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion> > {
public:
    // XP2 declaration 0x229b450
    static const char * GetPropertySql();
    // XP2 declaration 0x229b4e0
    static void AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::Project_YieldConversionReferenceCollection && yieldConversionsCollectionReference);
};

} // namespace GameCore::Definition
