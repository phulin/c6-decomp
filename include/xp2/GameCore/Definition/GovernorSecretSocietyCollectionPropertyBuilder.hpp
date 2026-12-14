#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class GovernorSecretSocietyCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::GovernorSecretSocietyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety>">> {
public:
    // XP2 declaration 0x22952b0
    static const char * GetPropertySql();
    // XP2 declaration 0x2295340
    static void AssignProperty(GameCore::Definition::Governor * governor, GameCore::Definition::SecretSocietyReferenceCollection && secretSocietyCollection);
};

} // namespace xp2::GameCore::Definition
