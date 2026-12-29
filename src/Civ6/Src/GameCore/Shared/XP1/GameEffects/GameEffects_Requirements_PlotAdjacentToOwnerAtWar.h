#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlotAdjacentToOwnerAtWar final : public GameEffects::Requirements::SimpleRequirement {
    int m_MinDistance;
    int m_MaxDistance;
    GameCore::Message::Handle m_OnUnitMovedEventHandle;
    GameCore::Message::Handle m_OnWarDeclaredHandle;
    GameCore::Message::Handle m_OnPeaceDeclaredHandle;
public:
    // XP2 declaration 0x23c52d0
    // XP2 declaration 0x23c5380
    virtual ~PlotAdjacentToOwnerAtWar();
    // XP2 declaration 0x23c4f80
    static const char * GetTypeName();
    // XP2 declaration 0x23c4f90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c4fa0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c53a0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23c54e0
    void OnUnitMoved(GameCore::Unit::Instance * pUnit, const GameCore::PlotCoord & from, const GameCore::PlotCoord & to);
    // XP2 declaration 0x23c5590
    void OnWarDeclared(const GameEffects::PlayerReference & a, const GameEffects::PlayerReference & b, GameCore::WarTypes);
    // XP2 declaration 0x23c5600
    void OnPeaceDeclared(const GameEffects::PlayerReference & a, const GameEffects::PlayerReference & b);
};

} // namespace GameEffects::Requirements
