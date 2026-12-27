#include "GameCore/Interfaces/ITradeManager1.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/TradeManager/Reflection/Constants1.hpp"
#include "GameCore/TradeManager/Reflection/Variants1.hpp"
#include "Types/guid_t.hpp"
#include "au/GameCore/Interfaces/ITradeManager1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c93620
::Types::GUID ITradeManager1::GetInterfaceId() {
    return {0x2fc63efd, 0xa7ea, 0x41c5,
            {0xa6, 0xd8, 0xeb, 0xfa, 0x33, 0x3e, 0x65, 0xde}};
}

} // namespace GameCore::Interfaces
