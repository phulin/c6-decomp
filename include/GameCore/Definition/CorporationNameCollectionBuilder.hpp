#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class CorporationNameCollectionBuilder {
public:
    static GameCore::Definition::CorporationName * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
