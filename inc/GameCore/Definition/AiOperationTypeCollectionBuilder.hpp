#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class AiOperationType; }

namespace GameCore::Definition {

class AiOperationTypeCollectionBuilder {
public:
    // XP2 declaration 0x21e8c30
    static GameCore::Definition::AiOperationType * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e8cd0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8ce0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
