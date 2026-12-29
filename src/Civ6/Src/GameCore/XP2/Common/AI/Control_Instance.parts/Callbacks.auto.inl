#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
namespace GameCore::AI::Control {
inline const ::String::Basic & Callbacks::GetName() const {
    return s_DefaultName;
}
}
