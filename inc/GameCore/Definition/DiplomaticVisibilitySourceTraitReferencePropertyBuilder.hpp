#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class DiplomaticVisibilitySource; }
namespace GameCore::Definition { class Trait; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticVisibilitySourceTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticVisibilitySourceTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228cd30
    static const char * GetPropertySql();
    // XP2 declaration 0x228cd40
    static void AssignProperty(GameCore::Definition::DiplomaticVisibilitySource * diplomaticVisibilitySource, const GameCore::Definition::Trait * traitReference);
};

} // namespace GameCore::Definition
