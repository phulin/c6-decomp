#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/ImprovementTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameEffects::Effects {

class AdjustPlayerValidImprovement final : public GameEffects::Effects::PlayerEffect {
    ::Types::Vector<GameCore::ImprovementTypes, ::Types::LinearAlloc::Default<1, 0> > m_Improvements;
public:
    // XP2 declaration 0x2352150
    static const char * GetTypeName();
    // XP2 declaration 0x2352160
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2352170
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2352240
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23522a0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
