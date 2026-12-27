#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Adjacency_YieldChange; }
namespace GameCore::Definition { class Feature; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Adjacency_YieldChangeFeatureReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeFeatureReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2281f70
    static const char * GetPropertySql();
    // XP2 declaration 0x2281fd0
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Feature * featureReference);
};

} // namespace GameCore::Definition
