#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IQuestsManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c92af0
    IQuestsManager1();
    // XP2 declaration 0x2c92b10
    static ::Types::GUID GetInterfaceId();
};

} // namespace GameCore::Interfaces
