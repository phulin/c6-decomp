#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IGameCapabilities1 : public GameCore::Interfaces::ICvUnknown {
public:
    IGameCapabilities1();
    static ::Types::GUID GetInterfaceId();

    virtual bool HasCapability(const char * pszCapability) const = 0;
    virtual bool HasCapability(GameCore::Game::CapabilityTypes::Types eType) const = 0;
};

} // namespace GameCore::Interfaces
