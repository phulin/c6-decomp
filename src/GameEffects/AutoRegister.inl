#pragma once

#include "GameEffects/AutoRegister.hpp"
#include "GameEffects/Registry.inl"

namespace GameEffects {

// Linux XP2 template AutoRegister.AutoRegister
// Linux XP2 RVA 0x241b1d0
template<class BaseTypeT, class T>
AutoRegister<BaseTypeT, T>::AutoRegister() {
    Registry<BaseTypeT>::template Register<T>();
}

} // namespace GameEffects
