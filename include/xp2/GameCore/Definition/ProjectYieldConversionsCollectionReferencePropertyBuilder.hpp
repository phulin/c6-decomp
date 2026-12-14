#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ProjectYieldConversionsCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::ProjectYieldConversionsCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion>">> {
public:
    // XP2 declaration 0x229b450
    static const char * GetPropertySql();
    // XP2 declaration 0x229b4e0
    static void AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::Project_YieldConversionReferenceCollection && yieldConversionsCollectionReference);
};

} // namespace xp2::GameCore::Definition
