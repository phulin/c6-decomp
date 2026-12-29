#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotRequirement.h"

namespace GameEffects::Requirements {

class PlotResourceVisible final : public GameEffects::Requirements::PlotRequirement {
    GameCore::Message::Handle m_TileResourceVisibilityChangedEventHandle;
public:
    // XP2 declaration 0x238fbf0
    // XP2 declaration 0x238fc50
    virtual ~PlotResourceVisible();
    // XP2 declaration 0x238fc70
    static const char * GetTypeName();
    // XP2 declaration 0x238fc80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x238fc90
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x238fd40
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x238fdb0
    void OnTileResourceVisiblityChanged(const GameEffects::PlayerReference & player, const GameCore::ResourceTypes & eResource);
};

} // namespace GameEffects::Requirements
