#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class Resource_SeaStrategicCollectionBuilder {
public:
    static GameCore::Definition::Resource_SeaStrategic * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
