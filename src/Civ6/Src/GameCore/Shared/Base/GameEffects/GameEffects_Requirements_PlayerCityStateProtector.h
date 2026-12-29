#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerCityStateProtector final : public GameEffects::Requirements::SimpleRequirement {
    int m_iLowerBound;
    int m_iUpperBound;
    bool m_bNoLowerBound;
    bool m_bNoUpperBound;
    GameCore::Message::Handle m_OnTurnStartedHandle;
public:
    // XP2 declaration 0x237c560
    // XP2 declaration 0x237c5c0
    virtual ~PlayerCityStateProtector();
    // XP2 declaration 0x237c360
    static const char * GetTypeName();
    // XP2 declaration 0x237c370
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237c380
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x237c5e0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x237c6a0
    void OnTurnStarted(const GameEffects::PlayerReference player);
};

} // namespace GameEffects::Requirements
