#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class DeforestationEffectCollectionBuilder {
public:
    static GameCore::Definition::DeforestationEffect * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
