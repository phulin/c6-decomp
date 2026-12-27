#pragma once

#include "Libraries.hpp"

#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Types/GUID.hpp"

namespace GameCore::Interfaces {

class IGameHistoryManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c86ae0
    static ::Types::GUID GetInterfaceId();
    virtual int GetMajorMomentCountByPlayer(GameCore::PlayerTypes) const = 0;
    virtual int GetMinorMomentCountByPlayer(GameCore::PlayerTypes) const = 0;
};

} // namespace GameCore::Interfaces
