#pragma once

#include "Libraries.hpp"

namespace GameCore::Game { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameEffects { class IModifierObject; }
namespace GameEffects { class IModifierObjectInterface; }

#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/ModifierObjectTypeId.hpp"
#include "GameEffects/Objects/ModifierObject.hpp"
#include "GameEffects/PlotIndex.hpp"
#include "GameEffects/PlotReference.hpp"
#include "GameEffects/ProposedCombat.hpp"

namespace GameEffects::Objects {

class ProposedCombat : public GameEffects::Objects::ModifierObject, public GameEffects::IGameInterface, public GameEffects::IProposedCombatInterface, public GameEffects::IPlotInterface {
    GameEffects::ProposedCombat m_ProposedCombat;
public:
    // XP2 declaration 0x23ef160
    ProposedCombat(const GameEffects::ProposedCombat & proposedCombat);
    // XP2 declaration 0x23ef200
    // XP2 declaration 0x23ef250
    virtual ~ProposedCombat() = default;
    // XP2 declaration 0x23ef270
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;
    // XP2 declaration 0x23ef310
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);
    // XP2 declaration 0x23ef400
    virtual std::string ToString() const;
    // XP2 declaration 0x23ef630
    virtual bool IsTemporary() const;
    // XP2 declaration 0x23ef290
    virtual std::string GetTypeName() const;
    // XP2 declaration 0x23ef2d0
    virtual std::string GetName() const;
    // XP2 declaration 0x23ef540
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23ef5d0
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23ef640
    virtual GameEffects::ProposedCombat * EditCombat();
    // XP2 declaration 0x23ef660
    virtual const GameEffects::ProposedCombat * GetCombat() const;
    // XP2 declaration 0x23ef680
    virtual GameCore::Game::Instance * EditGame();
    // XP2 declaration 0x23ef6a0
    virtual const GameCore::Game::Instance * GetGame() const;
    // XP2 declaration 0x23ef6c0
    virtual const GameEffects::PlotReference GetPlot() const;
    // XP2 declaration 0x23ef6e0
    virtual const GameEffects::PlotIndex GetPlotIndex() const;
    // XP2 declaration 0x23ef710
    virtual const GameCore::PlotCoord GetPlotLocation() const;
    // XP2 declaration 0x23ef760
    virtual bool IsFixedLocation() const;
};

} // namespace GameEffects::Objects
