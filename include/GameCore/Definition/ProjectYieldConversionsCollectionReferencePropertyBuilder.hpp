#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ProjectYieldConversionsCollectionReferencePropertyBuilder : public CollectionPropertyBuilder<ProjectYieldConversionsCollectionReferencePropertyBuilder, Project_YieldConversionReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::Project_YieldConversionReferenceCollection && yieldConversionsCollectionReference);
};

} // namespace GameCore::Definition
