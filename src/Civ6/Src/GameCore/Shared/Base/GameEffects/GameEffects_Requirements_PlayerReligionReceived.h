#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerReligionReceived final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnCityChangesReligionEventHandle;
public:
    // XP2 declaration 0x2388c20
    // XP2 declaration 0x2388c80
    virtual ~PlayerReligionReceived();
    // XP2 declaration 0x2388b50
    static const char * GetTypeName();
    // XP2 declaration 0x2388b60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2388b70
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2388ca0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2388db0
    void OnCityChangedReligion(const GameEffects::CityReference & city, const GameCore::ReligionTypes & eBefore, const GameCore::ReligionTypes & eAfter);
};

} // namespace GameEffects::Requirements
