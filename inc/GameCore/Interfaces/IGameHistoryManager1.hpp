#pragma once

#include "Types/guid_t.hpp"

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

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c86ae0
inline ::Types::GUID IGameHistoryManager1::GetInterfaceId() {
    static const ::Types::GUID id = {0x9d901e23, 0xe587, 0x499c, {0x8b, 0x8e, 0x1f, 0x76, 0x7f, 0xd0, 0xbe, 0x50}};
    return id;
}

} // namespace GameCore::Interfaces
