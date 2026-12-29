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

class CityHasAnyWonder final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnBuildingConstructedHandle;
    GameCore::Message::Handle m_OnBuildingDestroyedHandle;
public:
    // XP2 declaration 0x2375180
    // XP2 declaration 0x2375200
    virtual ~CityHasAnyWonder();
    // XP2 declaration 0x2375030
    static const char * GetTypeName();
    // XP2 declaration 0x2375040
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2375050
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2375220
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23752d0
    void OnBuildingConstructed(const GameCore::City::Instance * city, const GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x2375350
    void OnBuildingDestroyed(const GameCore::City::Instance * city, const GameCore::BuildingTypes eBuilding);
};

} // namespace GameEffects::Requirements
