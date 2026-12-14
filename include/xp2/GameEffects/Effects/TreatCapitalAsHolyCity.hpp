#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class TreatCapitalAsHolyCity : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2371970
    static const char * GetTypeName();
    // XP2 declaration 0x2371980
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434dc0
    virtual ~TreatCapitalAsHolyCity();
    // XP2 declaration 0x24fad50
    TreatCapitalAsHolyCity();
private:
    bool m_bValue;  // 0x8
};

} // namespace xp2::GameEffects::Effects
