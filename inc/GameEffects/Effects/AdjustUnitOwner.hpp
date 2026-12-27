#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitOwner final : public GameEffects::Effects::UnitEffect {
    GameCore::PlayerTypes m_OwnerID;
public:
    // XP2 declaration 0x2359ec0
    static const char * GetTypeName();
    // XP2 declaration 0x2359ed0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2359ee0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2359f10
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2359f50
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x2359f60
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
