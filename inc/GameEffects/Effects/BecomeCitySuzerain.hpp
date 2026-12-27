#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class BecomeCitySuzerain final : public GameEffects::Effects::UnitEffect {
    bool m_bRemoveOthers;
public:
    // XP2 declaration 0x235e740
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235e720
    static const char * GetTypeName();
    // XP2 declaration 0x235e730
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235e7a0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x235e890
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x235e8a0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
