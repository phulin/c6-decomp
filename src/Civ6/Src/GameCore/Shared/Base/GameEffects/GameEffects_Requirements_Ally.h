#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class Ally final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnPlayerTurnStartHandle;
public:
    // XP2 declaration 0x2373f10
    // XP2 declaration 0x2373f70
    virtual ~Ally();
    // XP2 declaration 0x2373f90
    static const char * GetTypeName();
    // XP2 declaration 0x2373fa0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2373fb0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2374060
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23740f0
    void OnPlayerTurnStart(const GameEffects::PlayerReference & player);
};

} // namespace GameEffects::Requirements
