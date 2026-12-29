#pragma once

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

namespace GameEffects {

// Linux XP2 template Registry.GetTypes
// Linux XP2 RVA 0x241b4f0
template<class BaseTypeT>
typename Registry<BaseTypeT>::Types& Registry<BaseTypeT>::GetTypes() {
    static Types ms_types;
    return ms_types;
}

// Linux XP2 template Registry.Register
// Linux XP2 RVA 0x243f760
// Linux XP2 RVA 0x243de00
// Linux XP2 RVA 0x244cd30
template<class BaseTypeT>
template<class T>
void Registry<BaseTypeT>::Register() {
    GetTypes().emplace_back(new T());
}

} // namespace GameEffects
