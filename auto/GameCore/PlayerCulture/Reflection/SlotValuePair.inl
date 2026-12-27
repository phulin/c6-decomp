#pragma once
#include "GameCore/PlayerCulture/Reflection/SlotValuePair.hpp"
namespace GameCore::PlayerCulture::Reflection {
inline SlotValuePair::SlotValuePair(GameCore::HashID vid, int vindex)
    : id(vid), index(vindex) {}
}
