#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/WMDTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerWMDCount final : public GameEffects::Effects::PlayerEffect {
    GameCore::WMDTypes m_eType;
    int m_iAmount;
public:
    // XP2 declaration 0x23523d0
    static const char * GetTypeName();
    // XP2 declaration 0x23523e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23523f0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23524b0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2352500
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2352510
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
