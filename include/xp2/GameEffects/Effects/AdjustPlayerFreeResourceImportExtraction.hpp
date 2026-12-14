#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerFreeResourceImportExtraction : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d3a30
    static const char * GetTypeName();
    // XP2 declaration 0x23d3a40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437e40
    virtual ~AdjustPlayerFreeResourceImportExtraction();
    // XP2 declaration 0x25ffad0
    AdjustPlayerFreeResourceImportExtraction();
private:
    GameCore::ResourceTypes m_ResourceType;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
