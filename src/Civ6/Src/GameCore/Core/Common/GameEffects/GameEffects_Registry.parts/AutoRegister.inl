#pragma once

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/Registry.inl"

namespace GameEffects {

// Linux XP2 template AutoRegister.AutoRegister
// Linux XP2 RVA 0x241b1d0
template<class BaseTypeT, class T>
AutoRegister<BaseTypeT, T>::AutoRegister() {
    Registry<BaseTypeT>::template Register<T>();
}

} // namespace GameEffects
