#pragma once
#include "GameEffects/ModifierFlags.hpp"
namespace GameEffects {
inline ModifierFlags::ModifierFlags()
    : Permanent(false), RunOnce(false), NewOnly(false), Repeatable(false) {}
}
