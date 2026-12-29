#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
namespace GameCore::PlayerCulture::Reflection {
inline SlotValuePair::SlotValuePair(GameCore::HashID vid, int vindex)
    : id(vid), index(vindex) {}
}
