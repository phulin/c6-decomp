#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228cc40
    static const char * GetPropertySql();
    // XP2 declaration 0x228ccd0
    static void AssignProperty(GameCore::Definition::DiplomaticVisibilitySource * diplomaticVisibilitySource, const GameCore::Definition::GreatPersonIndividual * greatPersonIndividualReference);
};

} // namespace xp2::GameCore::Definition
