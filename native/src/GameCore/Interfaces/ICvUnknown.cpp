#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "Types/guid_t.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x293b2f0
::Types::GUID ICvUnknown::GetInterfaceId() {
    return {0xd70014ae, 0xd960, 0x4668,
            {0xbd, 0x97, 0x88, 0xa9, 0xc5, 0xb3, 0x6b, 0x9a}};
}

} // namespace GameCore::Interfaces

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x290bba0
void ICvUnknown::operator delete(void * p) {
    if (p) static_cast<ICvUnknown*>(p)->Destroy();
}

} // namespace GameCore::Interfaces
