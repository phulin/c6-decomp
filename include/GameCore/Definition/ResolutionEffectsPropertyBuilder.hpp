#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ResolutionEffectsPropertyBuilder : public CollectionPropertyBuilder<ResolutionEffectsPropertyBuilder, ResolutionEffectReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Resolution * resolution, GameCore::Definition::ResolutionEffectReferenceCollection && effects);
};

} // namespace GameCore::Definition
