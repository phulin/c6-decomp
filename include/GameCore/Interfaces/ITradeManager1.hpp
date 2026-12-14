#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class ITradeManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c93600
    ITradeManager1();
    // XP2 declaration 0x2c93620
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
