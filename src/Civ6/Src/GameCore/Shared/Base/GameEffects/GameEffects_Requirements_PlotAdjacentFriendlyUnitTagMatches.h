#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameEffects::Requirements {

class PlotAdjacentFriendlyUnitTagMatches final : public GameEffects::Requirements::SimpleRequirement {
    std::vector<bool, std::allocator<bool> > m_ValidUnitTypes;
    bool m_bIncludeCenter;
    GameCore::Message::Handle m_OnUnitMovedEventHandle;
public:
    // XP2 declaration 0x238a860
    // XP2 declaration 0x238a8d0
    virtual ~PlotAdjacentFriendlyUnitTagMatches();
    // XP2 declaration 0x238a530
    static const char * GetTypeName();
    // XP2 declaration 0x238a540
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x238a5d0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x238a8f0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x238ac20
    void OnUnitMoved(GameCore::Unit::Instance * pUnit, const GameCore::PlotCoord & from, const GameCore::PlotCoord & to);
    bool CheckForUnit(GameCore::PlayerTypes, GameCore::PlotCoord, uint, GameEffects::RequirementState &);
    // XP2 declaration 0x238abd0
    bool IsFriendlyUnit(GameCore::PlayerTypes eThisPlayer, const GameCore::Player::Instance & otherPlayer) const;
};

} // namespace GameEffects::Requirements

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238abd0
inline bool PlotAdjacentFriendlyUnitTagMatches::IsFriendlyUnit(
        GameCore::PlayerTypes observer, const GameCore::Player::Instance& other) const {
    return other.GetID() == observer || other.GetInfluence().GetSuzerain() == observer ||
           other.GetDiplomacy().HasAllied(observer);
}

} // namespace GameEffects::Requirements
