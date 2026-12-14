#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCorpsArmyPrereq : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2349bb0
    static const char * GetTypeName();
    // XP2 declaration 0x2349bc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24317d0
    virtual ~AdjustCorpsArmyPrereq();
    // XP2 declaration 0x247fda0
    AdjustCorpsArmyPrereq();
private:
    bool m_bCorps;  // 0x8
    GameCore::DomainTypes m_eDomain;  // 0xc
    GameCore::CivicTypes m_eCivic;  // 0x10
    GameCore::TechTypes m_eTech;  // 0x14
};

} // namespace xp2::GameEffects::Effects
