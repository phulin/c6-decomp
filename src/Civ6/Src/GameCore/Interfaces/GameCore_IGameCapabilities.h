#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Game_CapabilityTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameCore::Interfaces {

class IGameCapabilities1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x293b310
    static ::Types::GUID GetInterfaceId();
    virtual bool HasCapability(const char *) const = 0;
    virtual bool HasCapability(GameCore::Game::CapabilityTypes::Types) const = 0;
};

} // namespace GameCore::Interfaces

namespace GameCore::Interfaces {
inline ::Types::GUID IGameCapabilities1::GetInterfaceId() {
    static const ::Types::GUID id = {0xcfd08693, 0xfa4a, 0x4d15,
            {0xb7, 0x9f, 0x45, 0x5a, 0xd5, 0x18, 0x8c, 0xe4}};
    return id;
}
}
