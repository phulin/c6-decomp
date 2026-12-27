#pragma once

#include "Libraries.hpp"

#include "GameCore/Game/CapabilityTypes/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "Types/GUID.hpp"

namespace GameCore::Interfaces {

class IGameCapabilities1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x293b310
    static ::Types::GUID GetInterfaceId();
    virtual bool HasCapability(const char *) const = 0;
    virtual bool HasCapability(GameCore::Game::CapabilityTypes::Types) const = 0;
};

} // namespace GameCore::Interfaces
