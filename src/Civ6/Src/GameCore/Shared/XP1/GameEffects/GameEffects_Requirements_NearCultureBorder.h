#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class NearCultureBorder final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnPlayerTurnStartHandle;
    int m_AllowedDistance;
    int m_NumberUnits;
    int m_iNumberOfTurnsToIgnoreTroopsAfterLiberation;
public:
    // XP2 declaration 0x23b5ca0
    // XP2 declaration 0x23b5d00
    virtual ~NearCultureBorder();
    // XP2 declaration 0x23b5ab0
    static const char * GetTypeName();
    // XP2 declaration 0x23b5ac0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b5ad0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b5d20
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b61d0
    void OnPlayerTurnStart(const GameEffects::PlayerReference & player);
};

} // namespace GameEffects::Requirements
