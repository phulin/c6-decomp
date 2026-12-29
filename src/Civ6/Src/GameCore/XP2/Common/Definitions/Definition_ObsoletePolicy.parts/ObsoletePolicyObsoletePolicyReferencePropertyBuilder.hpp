#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class ObsoletePolicy; }
namespace GameCore::Definition { class Policy; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class ObsoletePolicyObsoletePolicyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ObsoletePolicyObsoletePolicyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a660
    static const char * GetPropertySql();
    // XP2 declaration 0x229a6a0
    static void AssignProperty(GameCore::Definition::ObsoletePolicy * obsoletePolicy, const GameCore::Definition::Policy * obsoletePolicyReference);
};

} // namespace GameCore::Definition
