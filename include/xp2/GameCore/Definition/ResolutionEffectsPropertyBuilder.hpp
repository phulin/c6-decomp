#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ResolutionEffectsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::ResolutionEffectsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ResolutionEffect>">> {
public:
    // XP2 declaration 0x231f4f0
    static const char * GetPropertySql();
    // XP2 declaration 0x231f580
    static void AssignProperty(GameCore::Definition::Resolution * resolution, GameCore::Definition::ResolutionEffectReferenceCollection && effects);
};

} // namespace xp2::GameCore::Definition
