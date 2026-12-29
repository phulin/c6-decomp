#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerIsNeighbor final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnCityBuiltHandle;
    GameCore::Message::Handle m_OnCityDestroyedHandle;
public:
    // XP2 declaration 0x2386530
    // XP2 declaration 0x23865b0
    virtual ~PlayerIsNeighbor();
    // XP2 declaration 0x2386520
    static const char * GetTypeName();
    // XP2 declaration 0x23865d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23865e0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2386720
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2386790
    void OnCityChanged(const GameEffects::CityReference & a);
};

} // namespace GameEffects::Requirements
