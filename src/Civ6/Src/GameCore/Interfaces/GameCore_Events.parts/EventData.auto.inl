#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
namespace GameCore::Events {
inline EventData::EventData(uint hWantType) {
    hType = hWantType;
}
}
