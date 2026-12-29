#pragma once

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_SimpleModifierDefinition.h"
namespace GameEffects {
inline ModifierFlags::ModifierFlags()
    : Permanent(false), RunOnce(false), NewOnly(false), Repeatable(false) {}
}
