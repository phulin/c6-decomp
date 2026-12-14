#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitMandatoryObsoleteCivicReferencePropertyBuilder : public ScalerPropertyBuilder<UnitMandatoryObsoleteCivicReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Civic * mandatoryObsoleteCivicReference);
};

} // namespace GameCore::Definition
