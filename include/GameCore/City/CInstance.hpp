#pragma once

#include "c6/auto_variable.hpp"
#include "xp2/types.hpp"
#include "GameCore/City/IInstance.hpp"

namespace GameCore::City {

class CInstance : public GameCore::City::IInstance {
public:
    // XP2 declaration 0x286d140
    // XP2 declaration 0x286d170
    virtual ~CInstance();
private:
    ::c6::FAutoVariable<bool, GameCore::City::CInstance> m_bDelayedDeath;  // 0x200
};

} // namespace GameCore::City
