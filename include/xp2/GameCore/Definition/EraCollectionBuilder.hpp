#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class EraCollectionBuilder {
public:
    // XP2 declaration 0x21f7bf0
    static GameCore::Definition::Era * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f7e80
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f7e90
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
