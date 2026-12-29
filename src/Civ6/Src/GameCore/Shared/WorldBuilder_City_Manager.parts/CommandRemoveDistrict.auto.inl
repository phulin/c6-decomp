#pragma once
#include "Civ6/Src/GameCore/Shared/WorldBuilder_City_Manager.h"
namespace GameCore::WorldBuilder::City {
inline uint CommandRemoveDistrict::GetType() const {
    return 0xefc40eea;
}
}
