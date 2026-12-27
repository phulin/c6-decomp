#include "GameCore/Interfaces/IDiplomacyManager1.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "Types/guid_t.hpp"
#include "au/GameCore/Interfaces/IDiplomacyManager1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c85700
::Types::GUID IDiplomacyManager1::GetInterfaceId() {
    return {0x702240e9, 0xf75b, 0x4088,
            {0x85, 0xef, 0x57, 0xce, 0x52, 0x2d, 0xdf, 0x9e}};
}

} // namespace GameCore::Interfaces
