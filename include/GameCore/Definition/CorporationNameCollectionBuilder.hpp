#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class CorporationNameCollectionBuilder {
public:
    // XP2 declaration 0x21f1a70
    static GameCore::Definition::CorporationName * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
