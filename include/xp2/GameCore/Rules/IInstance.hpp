#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICore.hpp"

namespace xp2::GameCore::Rules {

class IInstance : public GameCore::Interfaces::ICore {
public:
    // XP2 declaration 0x2bd3ce0
    IInstance();
    // XP2 declaration 0x2bd3df0
    virtual ~IInstance();
    // XP2 declaration 0x2bd3e00
    virtual void InitializePostLoad();
};

} // namespace xp2::GameCore::Rules
