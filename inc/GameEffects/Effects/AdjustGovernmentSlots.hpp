#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/GovernmentSlotTypes.hpp"
#include "GameCore/GovernmentTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameEffects::Effects {

class AdjustGovernmentSlots final : public GameEffects::Effects::PlayerEffect {
    GameCore::GovernmentTypes m_GovernmentType;
    ::Types::Vector<GameCore::GovernmentSlotTypes, ::Types::LinearAlloc::Default<1, 0> > m_GovernmentSlotTypes;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_Amounts;
public:
    // XP2 declaration 0x23d0a30
    static const char * GetTypeName();
    // XP2 declaration 0x23d0a40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d0a50
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d0bf0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d0cb0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
