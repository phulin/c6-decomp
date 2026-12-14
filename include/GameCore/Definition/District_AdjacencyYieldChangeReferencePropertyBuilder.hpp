#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class District_AdjacencyYieldChangeReferencePropertyBuilder : public ScalerPropertyBuilder<District_AdjacencyYieldChangeReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::District_Adjacency * district_Adjacency, const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference);
};

} // namespace GameCore::Definition
