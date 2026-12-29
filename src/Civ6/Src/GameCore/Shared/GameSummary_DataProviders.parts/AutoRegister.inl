#pragma once

#include "Civ6/Src/GameCore/Shared/GameSummary_DataProviders.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_DataProviders.parts/Registry.inl"

namespace GameCore::GameSummary {

// Linux XP2 template GameSummary.AutoRegister.AutoRegister
// Linux XP2 RVA 0x2645760
template<class BaseTypeT, class T>
AutoRegister<BaseTypeT, T>::AutoRegister() {
    Registry<BaseTypeT>::template Register<T>();
}

} // namespace GameCore::GameSummary
