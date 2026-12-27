#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "Types/guid_t.hpp"
#include "au/GameCore/Interfaces/IEngineUtility1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x290bbc0
::Types::GUID IEngineUtility1::GetInterfaceId() {
    return {0x27ce99c2, 0x78a8, 0x41d5,
            {0x91, 0xa2, 0x56, 0x7c, 0x08, 0x3e, 0x47, 0xaf}};
}

} // namespace GameCore::Interfaces
