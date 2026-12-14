#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GovernorSecretSocietyCollectionPropertyBuilder : public CollectionPropertyBuilder<GovernorSecretSocietyCollectionPropertyBuilder, SecretSocietyReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Governor * governor, GameCore::Definition::SecretSocietyReferenceCollection && secretSocietyCollection);
};

} // namespace GameCore::Definition
