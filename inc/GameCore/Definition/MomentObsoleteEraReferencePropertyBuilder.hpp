#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class Moment; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class MomentObsoleteEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MomentObsoleteEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299dc0
    static const char * GetPropertySql();
    // XP2 declaration 0x2299dd0
    static void AssignProperty(GameCore::Definition::Moment * moment, const GameCore::Definition::Era * obsoleteEraReference);
};

} // namespace GameCore::Definition
