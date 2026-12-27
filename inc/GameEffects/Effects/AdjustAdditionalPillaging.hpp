#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/DistrictTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/PlunderTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustAdditionalPillaging final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
    GameCore::DistrictTypes m_DistrictType;
    GameCore::ImprovementTypes m_ImprovementType;
    GameCore::PlunderTypes m_PlunderType;
public:
    // XP2 declaration 0x23cccc0
    static const char * GetTypeName();
    // XP2 declaration 0x23cccd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ccce0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23cce50
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23cce70
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
