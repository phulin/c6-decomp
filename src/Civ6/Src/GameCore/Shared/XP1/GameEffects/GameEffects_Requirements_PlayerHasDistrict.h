#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::District { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerHasDistrict final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnDistrictConstructedHandle;
    GameCore::DistrictTypes m_eDistrict;
public:
    // XP2 declaration 0x23bce80
    // XP2 declaration 0x23bcee0
    virtual ~PlayerHasDistrict();
    // XP2 declaration 0x23bcd50
    static const char * GetTypeName();
    // XP2 declaration 0x23bcd60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23bcd70
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23bcf00
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23bcf70
    void OnDistrictCompleted(const GameCore::District::Instance * pkDistrict, bool bOriginalConstruction);
};

} // namespace GameEffects::Requirements
