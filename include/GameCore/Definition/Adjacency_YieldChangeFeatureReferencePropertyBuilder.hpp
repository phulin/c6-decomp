#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Adjacency_YieldChangeFeatureReferencePropertyBuilder : public ScalerPropertyBuilder<Adjacency_YieldChangeFeatureReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Feature * featureReference);
};

} // namespace GameCore::Definition
