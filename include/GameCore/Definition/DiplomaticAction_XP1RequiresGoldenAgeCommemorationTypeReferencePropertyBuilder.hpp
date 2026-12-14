#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder : public ScalerPropertyBuilder<DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::DiplomaticAction_XP1 * diplomaticAction_XP1, const GameCore::Definition::CommemorationType * requiresGoldenAgeCommemorationTypeReference);
};

} // namespace GameCore::Definition
