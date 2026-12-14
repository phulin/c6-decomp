#include "GameCore/Map/Plot/Reflection/CityAttributes1.hpp"

namespace GameCore::Map::Plot::Reflection {

// Linux XP2 RVA 0x27f8c50
bool CityAttributes1::IsValid() const {
    return player != -1;
}

} // namespace GameCore::Map::Plot::Reflection
