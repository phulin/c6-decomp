#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class CityIsOwnerCapitalContinent final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnCapitalChangedHandle;
public:
    // XP2 declaration 0x2377360
    // XP2 declaration 0x23773c0
    virtual ~CityIsOwnerCapitalContinent();
    // XP2 declaration 0x2377270
    static const char * GetTypeName();
    // XP2 declaration 0x2377280
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2377290
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23773e0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2377490
    void OnCapitalChanged(GameCore::PlayerTypes p);
};

} // namespace GameEffects::Requirements
