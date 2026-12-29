#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class CityIsProducingProject final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnTurnBeginsHandle;
public:
    // XP2 declaration 0x23775c0
    // XP2 declaration 0x2377620
    virtual ~CityIsProducingProject();
    // XP2 declaration 0x23774d0
    static const char * GetTypeName();
    // XP2 declaration 0x23774e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23774f0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2377640
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23776b0
    void OnTurnBegins(const GameCore::PlayerTypes ePlayer);
};

} // namespace GameEffects::Requirements
