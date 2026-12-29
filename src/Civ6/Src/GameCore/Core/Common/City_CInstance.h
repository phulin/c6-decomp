#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

namespace GameCore::City {

class CInstance : public GameCore::City::IInstance {
protected:
    FAutoVariable<bool, GameCore::City::CInstance> m_bDelayedDeath;
public:
    // XP2 declaration 0x286d0b0
    CInstance();
    // XP2 declaration 0x286d140
    // XP2 declaration 0x286d170
    virtual ~CInstance();
    virtual const char * GetName() const = 0;
    // XP2 declaration 0x20bd090
    bool IsDelayedDeath() const;
};

} // namespace GameCore::City

namespace GameCore::City {
inline bool CInstance::IsDelayedDeath() const {
    return m_bDelayedDeath.get();
}
}
