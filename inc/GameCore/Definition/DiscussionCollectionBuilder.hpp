#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Discussion; }

namespace GameCore::Definition {

class DiscussionCollectionBuilder {
public:
    // XP2 declaration 0x21f46f0
    static GameCore::Definition::Discussion * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f4820
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f4830
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
