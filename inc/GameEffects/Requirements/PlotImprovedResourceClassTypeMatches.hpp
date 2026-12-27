#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/PlotRequirement.hpp"

namespace GameEffects::Requirements {

class PlotImprovedResourceClassTypeMatches final : public GameEffects::Requirements::PlotRequirement {
    std::string m_ResourceClassType;
    GameCore::Message::Handle m_ResourceHarvestedHandle;
    GameCore::Message::Handle m_TileResourceVisibilityChangedEventHandle;
    GameCore::Message::Handle m_ImprovementConstructedEventHandle;
    GameCore::Message::Handle m_ImprovementDestroyedEventHandle;
    GameCore::Message::Handle m_ImprovementPillagedEventHandle;
    GameCore::Message::Handle m_ImprovementRepairedEventHandle;
public:
    // XP2 declaration 0x2641a90
    // XP2 declaration 0x2641bc0
    virtual ~PlotImprovedResourceClassTypeMatches();
    // XP2 declaration 0x2641520
    static const char * GetTypeName();
    // XP2 declaration 0x2641530
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2641540
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2641be0
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x2641d50
    void OnResourceChangedConst(const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x2641da0
    void OnImprovementConstructedOrDestroyed(const GameCore::Map::Plot::Instance * plot, GameCore::ImprovementTypes improvement);
    // XP2 declaration 0x2641df0
    void OnTileResourceVisiblityChanged(const GameEffects::PlayerReference & player, const GameCore::ResourceTypes & eResource);
};

} // namespace GameEffects::Requirements
