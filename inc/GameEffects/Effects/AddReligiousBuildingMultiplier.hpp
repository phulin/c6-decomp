#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AddReligiousBuildingMultiplier final : public GameEffects::Effects::PlayerEffect {
    GameCore::YieldTypes m_YieldType;
    int m_iMultiplier;
    bool m_bFounder;
public:
    // XP2 declaration 0x2344490
    static const char * GetTypeName();
    // XP2 declaration 0x23444a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23444b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23445a0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23445d0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23445e0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
