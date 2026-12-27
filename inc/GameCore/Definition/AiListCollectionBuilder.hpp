#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class AiList; }

namespace GameCore::Definition {

class AiListCollectionBuilder {
public:
    // XP2 declaration 0x21e8a10
    static GameCore::Definition::AiList * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e8bb0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8bc0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
