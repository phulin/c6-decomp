#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Effects_BaseEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameEffects::Effects {

class MapRemoveCliffsInDirection : public GameEffects::Effects::BaseEffect {
    int m_iRadius;
    uint m_uiDirectionMask;
public:
    // XP2 declaration 0x24f4bb0
    MapRemoveCliffsInDirection() = default;
    MapRemoveCliffsInDirection(const GameEffects::Effects::MapRemoveCliffsInDirection &);
    MapRemoveCliffsInDirection(GameEffects::Effects::MapRemoveCliffsInDirection &&);
    GameEffects::Effects::MapRemoveCliffsInDirection & operator=(const GameEffects::Effects::MapRemoveCliffsInDirection &);
    GameEffects::Effects::MapRemoveCliffsInDirection & operator=(GameEffects::Effects::MapRemoveCliffsInDirection &&);
    // XP2 declaration 0x2434b40
    virtual ~MapRemoveCliffsInDirection() = default;
    // XP2 declaration 0x236f940
    static const char * GetTypeName();
    // XP2 declaration 0x236f950
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236f960
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236f9f0
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x236fc90
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
};

} // namespace GameEffects::Effects
