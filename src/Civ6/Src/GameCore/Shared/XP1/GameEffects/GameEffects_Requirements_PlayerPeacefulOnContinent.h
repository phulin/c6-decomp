#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerPeacefulOnContinent final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnPeaceDeclaredHandle;
public:
    // XP2 declaration 0x23c25b0
    // XP2 declaration 0x23c2610
    virtual ~PlayerPeacefulOnContinent();
    // XP2 declaration 0x23c24e0
    static const char * GetTypeName();
    // XP2 declaration 0x23c24f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c2500
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c2630
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23c2780
    void OnPeaceDeclared(const GameEffects::PlayerReference & a, const GameEffects::PlayerReference & b);
};

} // namespace GameEffects::Requirements
