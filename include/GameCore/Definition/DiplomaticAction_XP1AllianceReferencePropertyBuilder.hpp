#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticAction_XP1AllianceReferencePropertyBuilder : public ScalerPropertyBuilder<DiplomaticAction_XP1AllianceReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::DiplomaticAction_XP1 * diplomaticAction_XP1, const GameCore::Definition::Alliance * allianceReference);
};

} // namespace GameCore::Definition
