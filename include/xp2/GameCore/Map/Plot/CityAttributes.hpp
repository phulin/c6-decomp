#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Map/Plot/ICityAttributes.hpp"

namespace xp2::GameCore::Map::Plot {

class CityAttributes : public GameCore::Map::Plot::ICityAttributes {
public:
    // XP2 declaration 0x2426880
    CityAttributes(const GameCore::Map::Plot::CityAttributes &);
    // XP2 declaration 0x27bbae0
    CityAttributes(GameCore::Map::Plot::CityAttributes &&);
    // XP2 declaration 0x27bbbf0
    CityAttributes();
private:
    xp2::Type<"GameCore::Map::Plot::Reflection::CityAttributes1"> m_kValues;  // 0x8
};

} // namespace xp2::GameCore::Map::Plot
