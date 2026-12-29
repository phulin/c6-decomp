#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlotImprovementTypeMatches final : public GameEffects::Requirements::SimpleRequirement {
    bool m_bFixedPlot;
    GameCore::Message::Handle m_UnitMovedEventHandle;
    GameCore::Message::Handle m_ImprovementConstructedEventHandle;
    GameCore::Message::Handle m_ImprovementDestroyedEventHandle;
    GameCore::Message::Handle m_ImprovementPillagedEventHandle;
    GameCore::Message::Handle m_ImprovementRepairedEventHandle;
    GameCore::ImprovementTypes m_eImprovementType;
    GameCore::PlayerTypes m_ePlayer;
public:
    // XP2 declaration 0x238e1c0
    // XP2 declaration 0x238e2b0
    virtual ~PlotImprovementTypeMatches();
    // XP2 declaration 0x238ddc0
    static const char * GetTypeName();
    // XP2 declaration 0x238ddd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x238dde0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x238e2d0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x238e3b0
    void OnImprovementConstructedOrDestroyed(const GameCore::Map::Plot::Instance * plot, GameCore::ImprovementTypes improvement);
};

} // namespace GameEffects::Requirements
