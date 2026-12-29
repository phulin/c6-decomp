#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerMajorityReligionIsOwner final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnCityChangesReligionEventHandle;
public:
    // XP2 declaration 0x23874b0
    // XP2 declaration 0x2387510
    virtual ~PlayerMajorityReligionIsOwner();
    // XP2 declaration 0x23873e0
    static const char * GetTypeName();
    // XP2 declaration 0x23873f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2387400
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2387530
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2387620
    void OnCityChangedReligion(const GameCore::City::Instance * city, const GameCore::ReligionTypes & eBefore, const GameCore::ReligionTypes & eAfter);
};

} // namespace GameEffects::Requirements
