#pragma once

#include "Libraries.hpp"

#include "FAutoVariable.hpp"
#include "GameCore/City/IInstance.hpp"

namespace GameCore::City {

class CInstance : public GameCore::City::IInstance {
protected:
    FAutoVariable<bool, GameCore::City::CInstance> m_bDelayedDeath;
public:
    // XP2 declaration 0x286d0b0
    CInstance();
    // XP2 declaration 0x286d140
    // XP2 declaration 0x286d170
    virtual ~CInstance() = default;
    virtual const char * GetName() const = 0;
    // XP2 declaration 0x20bd090
    bool IsDelayedDeath() const;
};

} // namespace GameCore::City
