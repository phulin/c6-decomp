#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class StartEraCollectionBuilder {
public:
    static StartEra* BuildDefinition(Database::IDatabaseQuery1* query);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
