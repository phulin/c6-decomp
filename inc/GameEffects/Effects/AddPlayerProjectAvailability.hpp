#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/ProjectTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AddPlayerProjectAvailability final : public GameEffects::Effects::PlayerEffect {
    GameCore::ProjectTypes m_ProjectType;
public:
    // XP2 declaration 0x2344080
    static const char * GetTypeName();
    // XP2 declaration 0x2344090
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23440a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2344110
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2344130
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2344150
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
