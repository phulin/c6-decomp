#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class CityFollowsPantheon final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnCityChangesPantheonEventHandle;
public:
    // XP2 declaration 0x2374c10
    // XP2 declaration 0x2374c70
    virtual ~CityFollowsPantheon();
    // XP2 declaration 0x2374b40
    static const char * GetTypeName();
    // XP2 declaration 0x2374b50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2374b60
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2374c90
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2374d10
    void OnCityChangedPantheon(const GameEffects::CityReference & city, const GameCore::BeliefTypes & eBefore, const GameCore::BeliefTypes & eAfter);
};

} // namespace GameEffects::Requirements
