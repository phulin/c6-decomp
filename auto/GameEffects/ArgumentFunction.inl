#pragma once
#include "GameEffects/ArgumentFunction.hpp"
namespace GameEffects {
inline ArgumentFunction::ArgumentFunction() {
    Add(this);
}
}
namespace GameEffects {
inline ArgumentFunction::~ArgumentFunction() {
    Remove(this);
}
}
