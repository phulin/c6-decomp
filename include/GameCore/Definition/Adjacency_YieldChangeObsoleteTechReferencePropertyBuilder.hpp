#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder : public ScalerPropertyBuilder<Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Technology * obsoleteTechReference);
};

} // namespace GameCore::Definition
