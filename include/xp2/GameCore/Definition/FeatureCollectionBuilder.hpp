#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class FeatureCollectionBuilder {
public:
    // XP2 declaration 0x21f8c40
    static GameCore::Definition::Feature * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9140
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9150
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
