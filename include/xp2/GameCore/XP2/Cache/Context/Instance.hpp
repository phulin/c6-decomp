#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/Context/Instance.hpp"

namespace xp2::GameCore::XP2::Cache::Context {

class Instance : public GameCore::Cache::Context::Instance {
public:
    // XP2 declaration 0x2d76300
    virtual void RegisterComponents(unsigned int uiParentComponentType);
    // XP2 declaration 0x2d76570
    virtual ~Instance();
    // XP2 declaration 0x2d76b30
    Instance();
};

} // namespace xp2::GameCore::XP2::Cache::Context
