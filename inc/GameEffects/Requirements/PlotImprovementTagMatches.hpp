#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/PlotRequirement.hpp"

namespace GameEffects::Requirements {

class PlotImprovementTagMatches final : public GameEffects::Requirements::PlotRequirement {
    GameCore::Message::Handle m_ImprovementConstructedEventHandle;
    GameCore::Message::Handle m_ImprovementDestroyedEventHandle;
    std::string m_Tag;
public:
    // XP2 declaration 0x238dc30
    // XP2 declaration 0x238dcc0
    virtual ~PlotImprovementTagMatches();
    // XP2 declaration 0x238d9e0
    static const char * GetTypeName();
    // XP2 declaration 0x238d9f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x238da00
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x238dce0
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x238dd60
    void OnImprovementConstructedOrDestroyed(const GameCore::Map::Plot::Instance * plot, GameCore::ImprovementTypes improvement);
};

} // namespace GameEffects::Requirements
