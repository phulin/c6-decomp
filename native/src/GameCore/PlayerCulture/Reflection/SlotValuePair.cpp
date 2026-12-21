#include "GameCore/PlayerCulture/Reflection/SlotValuePair.hpp"

namespace GameCore::PlayerCulture::Reflection {

// Linux XP2 RVA 0x27a1030
SlotValuePair::SlotValuePair(GameCore::HashID vid, int vindex)
    : id(vid), index(vindex) {}

} // namespace GameCore::PlayerCulture::Reflection
