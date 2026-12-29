#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Map::Resource {

class Builder {
public:
    // XP2 declaration 0x2d0bf00
    bool SetResourceType(GameCore::Map::Plot::Instance * pkPlot, GameCore::ResourceTypes eNewType, int iAmount);
    // XP2 declaration 0x2d0c470
    bool SetResourceCount(GameCore::Map::Plot::Instance * pkPlot, int iAmount);
    // XP2 declaration 0x2d0c500
    void ChangeResourceCount(GameCore::Map::Plot::Instance * pkPlot, int iChange);
    // XP2 declaration 0x2d0c530
    bool CanHaveResource(const GameCore::Map::Plot::Instance * pkPlot, GameCore::ResourceTypes eResource, bool bIgnoreExistingResource) const;
    // XP2 declaration 0x2d0c230
    bool UpdateRevealedAt(const GameCore::Map::Plot::Instance * pkPlot, GameCore::PlayerTypes eForPlayer);
    // XP2 declaration 0x2d0c860
    bool RestoreVisualState();
    // XP2 declaration 0x2d0c760
    bool RestoreVisualState(const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d0c9c0
    bool RestoreVisibility();
    // XP2 declaration 0x2d0c8b0
    bool RestoreVisibility(const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d0ca10
    bool SwapVisibility(GameCore::PlayerTypes ePrevPlayer);
};

} // namespace GameCore::Map::Resource

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_ValidFeature.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"
