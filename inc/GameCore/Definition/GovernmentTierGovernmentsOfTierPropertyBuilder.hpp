#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Government; }
namespace GameCore::Definition { class GovernmentTier; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/GovernmentReferenceCollection.hpp"

namespace GameCore::Definition {

class GovernmentTierGovernmentsOfTierPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernmentTierGovernmentsOfTierPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government> > {
public:
    // XP2 declaration 0x2294dd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2294e00
    static void AssignProperty(GameCore::Definition::GovernmentTier * governmentTier, GameCore::Definition::GovernmentReferenceCollection && governmentsOfTier);
};

} // namespace GameCore::Definition
