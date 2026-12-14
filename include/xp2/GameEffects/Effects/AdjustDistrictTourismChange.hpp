#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DistrictEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDistrictTourismChange : public GameEffects::Effects::DistrictEffect {
public:
    // XP2 declaration 0x234acf0
    static const char * GetTypeName();
    // XP2 declaration 0x234ad00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24319c0
    virtual ~AdjustDistrictTourismChange();
    // XP2 declaration 0x2484970
    AdjustDistrictTourismChange();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
