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

class AddPlayerBeliefYield final : public GameEffects::Effects::PlayerEffect {
    GameCore::BeliefYieldTypes m_BeliefYieldType;
    GameCore::YieldTypes m_YieldType;
    int m_iAmount;
    int m_iPerXItems;
    GameCore::DistrictTypes m_DistrictType;
public:
    // XP2 declaration 0x2343e50
    static const char * GetTypeName();
    // XP2 declaration 0x2343e60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2343e70
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2344030
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2344060
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2344070
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
