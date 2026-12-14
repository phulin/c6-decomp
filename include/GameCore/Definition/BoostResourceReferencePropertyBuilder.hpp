#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BoostResourceReferencePropertyBuilder : public ScalerPropertyBuilder<BoostResourceReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Resource * resourceReference);
};

} // namespace GameCore::Definition
