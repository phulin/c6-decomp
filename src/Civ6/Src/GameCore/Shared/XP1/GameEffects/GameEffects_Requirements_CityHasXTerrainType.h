#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class CityHasXTerrainType final : public GameEffects::Requirements::SimpleRequirement {
    int m_Amount;
    int m_bHills;
    GameCore::TerrainTypes m_eTerrainType;
    GameCore::Message::Handle m_OnCityConqueredHandle;
    GameCore::Message::Handle m_OnPlotAnnexedHandle;
public:
    // XP2 declaration 0x23b32c0
    // XP2 declaration 0x23b3340
    virtual ~CityHasXTerrainType();
    // XP2 declaration 0x23b3070
    static const char * GetTypeName();
    // XP2 declaration 0x23b3080
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b3090
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b3360
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b34a0
    void OnConstCityInstancePlayerTypes(const GameCore::City::Instance * city, GameCore::PlayerTypes ePlayer);
};

} // namespace GameEffects::Requirements
