#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/UnitOperationTypes.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustSpyOperationChance final : public GameEffects::Effects::UnitEffect {
    GameCore::UnitOperationTypes m_eOperationType;
    bool m_bOffensive;
    int m_iAmount;
public:
    // XP2 declaration 0x2354350
    static const char * GetTypeName();
    // XP2 declaration 0x2354360
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2354370
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2354460
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2354490
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
