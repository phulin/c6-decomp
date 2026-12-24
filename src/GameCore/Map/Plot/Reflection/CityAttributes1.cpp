#include "GameCore/Map/Plot/Reflection/CityAttributes1.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x27f8c50
bool Plot::Reflection::CityAttributes1::IsValid() const {
    return m_ePlayer != -1;
}

} // namespace GameCore::Map
