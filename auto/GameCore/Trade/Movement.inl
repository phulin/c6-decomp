#pragma once
#include "GameCore/Trade/Movement.hpp"
namespace GameCore::Trade {
inline Movement & Movement::GetInstance() {
    return ms_kInstance;
}
}
namespace GameCore::Trade {
inline Movement & Movement::Edit() {
    return ms_kInstance;
}
}
