#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class UnitPromotionCollectionBuilder {
public:
    static GameCore::Definition::UnitPromotion * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
