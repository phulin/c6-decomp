#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Governor; }
namespace GameCore::Definition { class SecretSociety; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/SecretSocietyReferenceCollection.hpp"

namespace GameCore::Definition {

class GovernorSecretSocietyCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernorSecretSocietyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety> > {
public:
    // XP2 declaration 0x22952b0
    static const char * GetPropertySql();
    // XP2 declaration 0x2295340
    static void AssignProperty(GameCore::Definition::Governor * governor, GameCore::Definition::SecretSocietyReferenceCollection && secretSocietyCollection);
};

} // namespace GameCore::Definition
