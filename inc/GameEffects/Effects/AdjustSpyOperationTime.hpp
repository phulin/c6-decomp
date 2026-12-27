#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/UnitOperationTypes.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustSpyOperationTime final : public GameEffects::Effects::UnitEffect {
    GameCore::UnitOperationTypes m_eOperationType;
    int m_iReductionPercent;
public:
    // XP2 declaration 0x23544c0
    static const char * GetTypeName();
    // XP2 declaration 0x23544d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23544e0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23545a0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23545c0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
