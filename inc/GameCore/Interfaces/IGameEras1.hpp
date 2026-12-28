#pragma once

#include "Types/guid_t.hpp"

#include "Libraries.hpp"

#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Types/GUID.hpp"

namespace GameCore::Interfaces {

class IGameEras1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c86ac0
    static ::Types::GUID GetInterfaceId();
    virtual int GetPlayerCurrentScore(GameCore::PlayerTypes) const = 0;
    virtual bool HasGoldenAge(GameCore::PlayerTypes) const = 0;
    virtual bool HasDarkAge(GameCore::PlayerTypes) const = 0;
};

} // namespace GameCore::Interfaces

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c86ac0
inline ::Types::GUID IGameEras1::GetInterfaceId() {
    static const ::Types::GUID id = {0x8f3c1ee, 0x67fc, 0x4a1e, {0xa2, 0x8a, 0x9e, 0xaa, 0xd0, 0x4c, 0xfd, 0xd8}};
    return id;
}

} // namespace GameCore::Interfaces
