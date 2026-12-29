#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerHasMet final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnHasMetEventHandle;
public:
    // XP2 declaration 0x2383650
    // XP2 declaration 0x23836b0
    virtual ~PlayerHasMet();
    // XP2 declaration 0x2383580
    static const char * GetTypeName();
    // XP2 declaration 0x2383590
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23835a0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23836d0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2383750
    void OnPlayersMet(GameEffects::PlayerReference a, GameEffects::PlayerReference b);
};

} // namespace GameEffects::Requirements
