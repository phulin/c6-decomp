#include "GameCore/Interfaces/IQuestsManager1.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c92af0
IQuestsManager1::IQuestsManager1() = default;

// Linux XP2 RVA 0x2c92b10
::Types::GUID IQuestsManager1::GetInterfaceId() {
    return {0xaa3d4999, 0x730c, 0x492a,
            {0x99, 0x20, 0xc7, 0x4f, 0x37, 0xb8, 0x9d, 0x90}};
}

} // namespace GameCore::Interfaces
