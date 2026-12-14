#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_ValidResourceResourceReferencePropertyBuilder : public ScalerPropertyBuilder<Improvement_ValidResourceResourceReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Improvement_ValidResource * improvement_ValidResource, const GameCore::Definition::Resource * resourceReference);
};

} // namespace GameCore::Definition
