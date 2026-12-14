#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class AiBuildSpecializationCollectionBuilder {
public:
    // XP2 declaration 0x21e85b0
    static GameCore::Definition::AiBuildSpecialization * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e8730
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8740
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
