#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerRockBandUnitAlbumSales final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
public:
    // XP2 declaration 0x23d4a20
    static const char * GetTypeName();
    // XP2 declaration 0x23d4a30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d4a70
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d4af0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d4b10
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
