#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class ResourceCorporationCollectionBuilder {
public:
    // XP2 declaration 0x2215640
    static GameCore::Definition::ResourceCorporation * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215740
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215750
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
