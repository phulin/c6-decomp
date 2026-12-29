#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class Moment; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class MomentMaximumGameEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MomentMaximumGameEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299d60
    static const char * GetPropertySql();
    // XP2 declaration 0x2299d70
    static void AssignProperty(GameCore::Definition::Moment * moment, const GameCore::Definition::Era * maximumGameEraReference);
};

} // namespace GameCore::Definition
