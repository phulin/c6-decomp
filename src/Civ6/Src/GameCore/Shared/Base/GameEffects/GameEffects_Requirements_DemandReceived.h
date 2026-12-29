#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class DemandReceived final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnDemandHandle;
public:
    // XP2 declaration 0x2378e20
    // XP2 declaration 0x2378e80
    virtual ~DemandReceived();
    // XP2 declaration 0x2378d50
    static const char * GetTypeName();
    // XP2 declaration 0x2378d60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2378d70
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2378ea0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2378f70
    void OnDemandReceived(const GameEffects::PlayerReference & sender, const GameEffects::PlayerReference & sendee);
};

} // namespace GameEffects::Requirements
