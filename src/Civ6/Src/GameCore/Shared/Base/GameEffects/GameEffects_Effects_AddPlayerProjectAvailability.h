#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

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
