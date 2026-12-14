#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class AiEventCollectionBuilder {
public:
    // XP2 declaration 0x21e87b0
    static GameCore::Definition::AiEvent * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e8830
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8840
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
