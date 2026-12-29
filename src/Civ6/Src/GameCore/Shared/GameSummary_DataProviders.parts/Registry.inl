#pragma once

#include "Civ6/Src/GameCore/Shared/GameSummary_DataProviders.h"

namespace GameCore::GameSummary {

// Linux XP2 template GameSummary.Registry.GetTypes
// Linux XP2 RVA 0x2645980
template<class BaseTypeT>
typename Registry<BaseTypeT>::Types& Registry<BaseTypeT>::GetTypes() {
    static Types ms_types;
    return ms_types;
}

// Linux XP2 template GameSummary.Registry.Register
// Linux XP2 RVA 0x2645910
template<class BaseTypeT>
template<class T>
void Registry<BaseTypeT>::Register() {
    GetTypes().emplace_back(new T());
}

} // namespace GameCore::GameSummary
