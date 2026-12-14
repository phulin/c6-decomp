#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticStateActionDiplomaticActionReferencePropertyBuilder : public ScalerPropertyBuilder<DiplomaticStateActionDiplomaticActionReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::DiplomaticStateAction * diplomaticStateAction, const GameCore::Definition::DiplomaticAction * diplomaticActionReference);
};

} // namespace GameCore::Definition
