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
