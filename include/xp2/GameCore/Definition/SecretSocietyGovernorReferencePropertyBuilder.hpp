#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class SecretSocietyGovernorReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::SecretSocietyGovernorReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2320f40
    static const char * GetPropertySql();
    // XP2 declaration 0x2320f50
    static void AssignProperty(GameCore::Definition::SecretSociety * secretSociety, const GameCore::Definition::Governor * governorReference);
};

} // namespace xp2::GameCore::Definition
