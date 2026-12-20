#include "GameCore/Map/Generator.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2d01930
bool Generator::IsValid() {
    return m_pkLuaState != nullptr;
}

// Linux XP2 RVA 0x29fb8d0
GameCore::Random & Generator::GetRandom() {
    return ms_kRandom;
}

} // namespace GameCore::Map
