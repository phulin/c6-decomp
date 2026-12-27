#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/UnitOperationTypes.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class ChangeUnitOperationAvailable final : public GameEffects::Effects::UnitEffect {
    GameCore::UnitOperationTypes m_eOperationType;
    bool m_bAvailable;
public:
    // XP2 declaration 0x23d97e0
    static const char * GetTypeName();
    // XP2 declaration 0x23d97f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d9800
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d98a0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d98c0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
