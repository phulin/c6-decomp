#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class TechnologyPrereq; }

namespace GameCore::Definition {

class TechnologyPrereqCollectionBuilder {
public:
    // XP2 declaration 0x2219920
    static GameCore::Definition::TechnologyPrereq * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22199c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22199d0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
