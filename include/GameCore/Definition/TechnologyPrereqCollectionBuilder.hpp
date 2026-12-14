#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class TechnologyPrereqCollectionBuilder {
public:
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
