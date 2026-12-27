#pragma once

#include "Libraries.hpp"

#include "GameCore/HashID.hpp"

namespace GameCore::PlayerCulture::Reflection {

struct SlotValuePair {
    GameCore::HashID id;
    int index;
    SlotValuePair();
    // XP2 declaration 0x27a1030
    SlotValuePair(GameCore::HashID vid, int vindex);
};

} // namespace GameCore::PlayerCulture::Reflection
