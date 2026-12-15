#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Map::River {

class IRiverDataModel {
public:
    virtual ~IRiverDataModel() = 0;
    IRiverDataModel();
};

} // namespace GameCore::Map::River
