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

class AttackerPlotImprovementDefenseStrength final : public GameEffects::Requirements::AttackerPlotRequirement {
    int m_iAmount;
    GameCore::Message::Handle m_ImprovementConstructedEventHandle;
    GameCore::Message::Handle m_ImprovementDestroyedEventHandle;
    GameCore::Message::Handle m_ImprovementPillagedEventHandle;
    GameCore::Message::Handle m_ImprovementRepairedEventHandle;
public:
    // XP2 declaration 0x2374420
    // XP2 declaration 0x2374550
    virtual ~AttackerPlotImprovementDefenseStrength();
    // XP2 declaration 0x2374140
    static const char * GetTypeName();
    // XP2 declaration 0x2374150
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2374160
    virtual bool AttackerPlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2374570
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x23745e0
    void OnImprovementConstructedOrDestroyed(const GameCore::Map::Plot::Instance * plot, GameCore::ImprovementTypes improvement);
};

} // namespace GameEffects::Requirements
