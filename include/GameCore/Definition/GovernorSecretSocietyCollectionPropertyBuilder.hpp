#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GovernorSecretSocietyCollectionPropertyBuilder : public CollectionPropertyBuilder<GovernorSecretSocietyCollectionPropertyBuilder, SecretSocietyReferenceCollection> {
public:
    // XP2 declaration 0x22952b0
    static const char * GetPropertySql();
    // XP2 declaration 0x2295340
    static void AssignProperty(GameCore::Definition::Governor * governor, GameCore::Definition::SecretSocietyReferenceCollection && secretSocietyCollection);
};

} // namespace GameCore::Definition
