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

class PlayerBuiltWonder final : public GameEffects::Requirements::SimpleRequirement {
    float m_WonderRatio;
    GameCore::Message::Handle m_OnBuildingConstructedHandle;
public:
    // XP2 declaration 0x237c1a0
    // XP2 declaration 0x237c200
    virtual ~PlayerBuiltWonder();
    // XP2 declaration 0x237c050
    static const char * GetTypeName();
    // XP2 declaration 0x237c060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237c070
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x237c220
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x237c2d0
    void OnBuildingCompleted(const GameCore::City::Instance * city, GameCore::BuildingTypes building, bool);
};

} // namespace GameEffects::Requirements
