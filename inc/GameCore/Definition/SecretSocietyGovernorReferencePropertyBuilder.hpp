#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Governor; }
namespace GameCore::Definition { class SecretSociety; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class SecretSocietyGovernorReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::SecretSocietyGovernorReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320f40
    static const char * GetPropertySql();
    // XP2 declaration 0x2320f50
    static void AssignProperty(GameCore::Definition::SecretSociety * secretSociety, const GameCore::Definition::Governor * governorReference);
};

} // namespace GameCore::Definition
