#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class TechnologyPolicyCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::TechnologyPolicyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>">> {
public:
    // XP2 declaration 0x2322370
    static const char * GetPropertySql();
    // XP2 declaration 0x2322380
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::PolicyReferenceCollection && policyCollection);
};

} // namespace xp2::GameCore::Definition
