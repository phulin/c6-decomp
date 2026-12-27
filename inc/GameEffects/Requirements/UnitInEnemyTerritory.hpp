#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class UnitInEnemyTerritory final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnUnitMovedEventHandle;
public:
    // XP2 declaration 0x2397190
    // XP2 declaration 0x23971f0
    virtual ~UnitInEnemyTerritory();
    // XP2 declaration 0x23970a0
    static const char * GetTypeName();
    // XP2 declaration 0x23970b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23970c0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2397210
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23972d0
    void OnUnitMoved(GameCore::Unit::Instance * pUnit, const GameCore::PlotCoord & from, const GameCore::PlotCoord & to);
};

} // namespace GameEffects::Requirements
