#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/BeliefYieldTypes.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AddReligiousBeliefYield final : public GameEffects::Effects::PlayerEffect {
    GameCore::BeliefYieldTypes m_BeliefYieldType;
    GameCore::YieldTypes m_YieldType;
    int m_iAmount;
    int m_iPerXItems;
    GameCore::DistrictTypes m_DistrictType;
public:
    // XP2 declaration 0x2344160
    static const char * GetTypeName();
    // XP2 declaration 0x2344170
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2344180
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2344340
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2344370
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2344380
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
