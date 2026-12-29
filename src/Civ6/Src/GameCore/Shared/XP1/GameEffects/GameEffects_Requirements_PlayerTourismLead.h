#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerTourismLead final : public GameEffects::Requirements::SimpleRequirement {
    int m_MinimumDelta;
    float m_Ratio;
    GameCore::Message::Handle m_OnPlayerTurnStartHandle;
public:
    // XP2 declaration 0x23c3650
    // XP2 declaration 0x23c36b0
    virtual ~PlayerTourismLead();
    // XP2 declaration 0x23c34a0
    static const char * GetTypeName();
    // XP2 declaration 0x23c34b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c34c0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c36d0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23c37d0
    void OnPlayerTurnStart(const GameEffects::PlayerReference & player);
};

} // namespace GameEffects::Requirements
