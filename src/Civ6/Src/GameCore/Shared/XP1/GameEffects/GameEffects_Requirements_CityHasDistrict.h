#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class CityHasDistrict final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::DistrictTypes m_DistrictType;
    bool m_bExactMatch;
    bool m_bMustBeFunctioning;
    GameCore::Message::Handle m_OnDistrictBuiltHandle;
    GameCore::Message::Handle m_OnDistrictDestroyedHandle;
    GameCore::Message::Handle m_OnDistrictPillagedHandle;
    GameCore::Message::Handle m_OnDistrictRepairedHandle;
public:
    // XP2 declaration 0x23b0720
    // XP2 declaration 0x23b07f0
    virtual ~CityHasDistrict();
    // XP2 declaration 0x23b0340
    static const char * GetTypeName();
    // XP2 declaration 0x23b0350
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b0430
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b0810
    virtual GameEffects::RequirementState Test();
};

} // namespace GameEffects::Requirements
