#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class SecretSocietyGovernorReferencePropertyBuilder : public ScalerPropertyBuilder<SecretSocietyGovernorReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::SecretSociety * secretSociety, const GameCore::Definition::Governor * governorReference);
};

} // namespace GameCore::Definition
