#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/AttackerPlotRequirement.hpp"

namespace GameEffects::Requirements {

class AttackerPlotImprovementTypeMatches final : public GameEffects::Requirements::AttackerPlotRequirement {
    GameCore::ImprovementTypes m_eImprovementType;
    GameCore::Message::Handle m_ImprovementConstructedEventHandle;
    GameCore::Message::Handle m_ImprovementDestroyedEventHandle;
public:
    // XP2 declaration 0x23747f0
    // XP2 declaration 0x2374870
    virtual ~AttackerPlotImprovementTypeMatches();
    // XP2 declaration 0x2374640
    static const char * GetTypeName();
    // XP2 declaration 0x2374650
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2374660
    virtual bool AttackerPlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2374890
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x23748c0
    void OnImprovementConstructedOrDestroyed(const GameCore::Map::Plot::Instance * plot, GameCore::ImprovementTypes improvement);
};

} // namespace GameEffects::Requirements
