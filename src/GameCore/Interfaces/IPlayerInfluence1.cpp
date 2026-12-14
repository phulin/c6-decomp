#include "GameCore/Interfaces/IPlayerInfluence1.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c8fec0
IPlayerInfluence1::IPlayerInfluence1() = default;

// Linux XP2 RVA 0x2c8fee0
::Types::GUID IPlayerInfluence1::GetInterfaceId() {
    return {0xb12f69f8, 0xc6b7, 0x4c74,
            {0x98, 0xd7, 0xa0, 0x5e, 0xfa, 0x83, 0x1f, 0xd6}};
}

} // namespace GameCore::Interfaces
