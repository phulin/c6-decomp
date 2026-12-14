#include "xp2/GameCore/Map/Plot/Reflection/CityAttributes1.hpp"

namespace xp2::GameCore::Map::Plot::Reflection {

// XP2 pending 0x27f8c50
bool CityAttributes1::IsValid() const {
    /* XP2 assembly
    0x27f8c50: cmp    BYTE PTR [rdi+0x14],0xff
    0x27f8c54: setne  al
    0x27f8c57: ret
    */
    xp2::unimplemented(0x27f8c50);
}

} // namespace xp2::GameCore::Map::Plot::Reflection
