#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "Types/guid_t.hpp"
#include "au/GameCore/Interfaces/ICvUnknown.cpp.h"

namespace GameCore::Interfaces {



} // namespace GameCore::Interfaces

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x290bba0
void ICvUnknown::operator delete(void * p) {
    if (p) static_cast<ICvUnknown*>(p)->Destroy();
}

} // namespace GameCore::Interfaces
