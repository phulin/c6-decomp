#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartBiasResourceResourceReferencePropertyBuilder : public ScalerPropertyBuilder<StartBiasResourceResourceReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::StartBiasResource * startBiasResource, const GameCore::Definition::Resource * resourceReference);
};

} // namespace GameCore::Definition
