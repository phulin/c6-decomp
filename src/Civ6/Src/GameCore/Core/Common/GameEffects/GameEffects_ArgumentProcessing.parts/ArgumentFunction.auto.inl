#pragma once
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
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
