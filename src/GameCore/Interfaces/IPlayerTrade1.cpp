#include "GameCore/Interfaces/IPlayerTrade1.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c90d40
IPlayerTrade1::IPlayerTrade1() = default;

// Linux XP2 RVA 0x2c90d60
::Types::GUID IPlayerTrade1::GetInterfaceId() {
    return {0x38523815, 0x4607, 0x4cc7,
            {0xb1, 0x28, 0xb8, 0xe7, 0xd6, 0xd3, 0x78, 0x48}};
}

} // namespace GameCore::Interfaces
