#pragma once

#include "GameEffects/Registry.hpp"

namespace GameEffects {

template<class BaseTypeT, class T>
class AutoRegister {
public:
    // Linux XP2 template AutoRegister.AutoRegister
    AutoRegister() {
        Registry<BaseTypeT>::template Register<T>();
    }
};

} // namespace GameEffects
