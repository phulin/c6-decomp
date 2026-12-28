#pragma once
#include "GameCore/AI/Control/Callbacks.hpp"
#include "String/Basic.hpp"
namespace GameCore::AI::Control {
inline const ::String::Basic & Callbacks::GetName() const {
    return s_DefaultName;
}
}
