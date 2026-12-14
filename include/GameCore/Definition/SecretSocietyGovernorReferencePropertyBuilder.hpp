#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class SecretSocietyGovernorReferencePropertyBuilder : public ScalerPropertyBuilder<SecretSocietyGovernorReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320f40
    static const char * GetPropertySql();
    // XP2 declaration 0x2320f50
    static void AssignProperty(GameCore::Definition::SecretSociety * secretSociety, const GameCore::Definition::Governor * governorReference);
};

} // namespace GameCore::Definition
