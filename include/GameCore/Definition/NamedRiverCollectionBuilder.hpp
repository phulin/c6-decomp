#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class NamedRiverCollectionBuilder {
public:
    static GameCore::Definition::NamedRiver * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
