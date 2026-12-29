#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerHasBuilding final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnBuildingConstructedHandle;
    GameCore::BuildingTypes m_eBuilding;
public:
    // XP2 declaration 0x23bc6c0
    // XP2 declaration 0x23bc720
    virtual ~PlayerHasBuilding();
    // XP2 declaration 0x23bc590
    static const char * GetTypeName();
    // XP2 declaration 0x23bc5a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23bc5b0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23bc740
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23bc7a0
    void OnBuildingCompleted(const GameCore::City::Instance * city, GameCore::BuildingTypes building, bool);
};

} // namespace GameEffects::Requirements
