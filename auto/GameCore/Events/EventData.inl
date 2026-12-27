#pragma once
#include "GameCore/Events/EventData.hpp"
namespace GameCore::Events {
inline EventData::EventData(uint hWantType) {
    hType = hWantType;
}
}
