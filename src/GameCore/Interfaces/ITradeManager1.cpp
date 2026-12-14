#include "GameCore/Interfaces/ITradeManager1.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c93600
ITradeManager1::ITradeManager1() = default;

// Linux XP2 RVA 0x2c93620
::Types::GUID ITradeManager1::GetInterfaceId() {
    return {0x2fc63efd, 0xa7ea, 0x41c5,
            {0xa6, 0xd8, 0xeb, 0xfa, 0x33, 0x3e, 0x65, 0xde}};
}

} // namespace GameCore::Interfaces
