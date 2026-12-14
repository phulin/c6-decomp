#pragma once

#include "GameCore/GameSummary/Registry.hpp"

namespace GameCore::GameSummary {

template<class BaseTypeT, class T>
class AutoRegister {
public:
    // Linux XP2 template GameSummary.AutoRegister.AutoRegister
    AutoRegister() {
        Registry<BaseTypeT>::template Register<T>();
    }
};

} // namespace GameCore::GameSummary
