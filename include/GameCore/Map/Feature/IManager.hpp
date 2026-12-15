#pragma once

#include "XP2/Types.hpp"

namespace Localization { class String; }

namespace GameCore::Map::Feature {

class IManager {
public:
    IManager();
    virtual Localization::String GetVolcanoName(int) const = 0;
    virtual Localization::String GetVolcanoName(GameCore::NamedVolcanoTypes) const = 0;
};

} // namespace GameCore::Map::Feature
