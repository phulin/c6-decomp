#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/PlotRequirement.hpp"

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
