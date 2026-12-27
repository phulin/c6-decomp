#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerTourismFavor final : public GameEffects::Effects::PlayerEffect {
    int m_iTourism;
    int m_iFavor;
public:
    // XP2 declaration 0x23d5510
    static const char * GetTypeName();
    // XP2 declaration 0x23d5520
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d5530
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d5600
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d5620
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d5640
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
