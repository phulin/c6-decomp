#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ResolutionEffectsPropertyBuilder : public CollectionPropertyBuilder<ResolutionEffectsPropertyBuilder, ResolutionEffectReferenceCollection> {
public:
    // XP2 declaration 0x231f4f0
    static const char * GetPropertySql();
    // XP2 declaration 0x231f580
    static void AssignProperty(GameCore::Definition::Resolution * resolution, GameCore::Definition::ResolutionEffectReferenceCollection && effects);
};

} // namespace GameCore::Definition
