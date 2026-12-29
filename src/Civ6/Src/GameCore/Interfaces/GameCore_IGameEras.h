#pragma once

#include "CivTech/Libs/Types/Types_GUID.h"

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"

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
