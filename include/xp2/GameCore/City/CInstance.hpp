#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/City/IInstance.hpp"

namespace xp2::GameCore::City {

class CInstance : public GameCore::City::IInstance {
public:
    // XP2 declaration 0x286d140
    // XP2 declaration 0x286d170
    virtual ~CInstance();
private:
    xp2::Type<"FAutoVariable<bool, GameCore::City::CInstance>"> m_bDelayedDeath;  // 0x200
};

} // namespace xp2::GameCore::City
