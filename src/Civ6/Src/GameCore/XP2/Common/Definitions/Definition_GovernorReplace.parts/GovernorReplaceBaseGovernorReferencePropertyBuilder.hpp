#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Governor; }
namespace GameCore::Definition { class GovernorReplace; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class GovernorReplaceBaseGovernorReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernorReplaceBaseGovernorReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2295ab0
    static const char * GetPropertySql();
    // XP2 declaration 0x2295af0
    static void AssignProperty(GameCore::Definition::GovernorReplace * governorReplace, const GameCore::Definition::Governor * baseGovernorReference);
};

} // namespace GameCore::Definition
