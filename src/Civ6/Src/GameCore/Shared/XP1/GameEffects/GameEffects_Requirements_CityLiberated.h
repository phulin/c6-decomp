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

class CityLiberated final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnCityLiberatedHandle;
    bool m_onlyOwnersCity;
public:
    // XP2 declaration 0x23b3620
    // XP2 declaration 0x23b3680
    virtual ~CityLiberated();
    // XP2 declaration 0x23b3500
    static const char * GetTypeName();
    // XP2 declaration 0x23b3510
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b3520
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b36a0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b37a0
    void OnCityLiberated(GameCore::PlayerTypes eLiberator, const GameCore::City::Instance * city);
};

} // namespace GameEffects::Requirements
