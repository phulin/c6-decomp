#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICore.hpp"

namespace GameCore::Rules {

class IInstance : public GameCore::Interfaces::ICore {
public:
    // XP2 declaration 0x2bd3ce0
    IInstance();
    // XP2 declaration 0x2bd3df0
    virtual ~IInstance();
    virtual void InitializePostLoad();
};

} // namespace GameCore::Rules
