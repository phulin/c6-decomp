#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class Instance; }
namespace GameEffects { class IModifierObject; }
namespace GameEffects { class IModifierObjectInterface; }

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Objects_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Objects {

class Belief : public GameEffects::Objects::ModifierObject, public GameEffects::IBeliefInterface, public GameEffects::IReligionInterface, public GameEffects::IGameInterface {
    GameEffects::BeliefReference m_Belief;
public:
    // XP2 declaration 0x23e8620
    Belief(const GameEffects::BeliefReference & belief);
    // XP2 declaration 0x23e86b0
    virtual ~Belief() = default;
    // XP2 declaration 0x23e86d0
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;
    // XP2 declaration 0x23e87b0
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);
    // XP2 declaration 0x23e88a0
    virtual std::string ToString() const;
    // XP2 declaration 0x23e8a30
    virtual bool IsTemporary() const;
    // XP2 declaration 0x23e86f0
    virtual std::string GetTypeName() const;
    // XP2 declaration 0x23e8730
    virtual std::string GetName() const;
    // XP2 declaration 0x23e8a40
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23e8b00
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23e8b80
    virtual const GameEffects::BeliefReference GetBelief() const;
    // XP2 declaration 0x23e8ba0
    virtual const GameEffects::ReligionReference GetReligion() const;
    // XP2 declaration 0x23e8bc0
    virtual GameCore::Game::Instance * EditGame();
    // XP2 declaration 0x23e8be0
    virtual const GameCore::Game::Instance * GetGame() const;
};

} // namespace GameEffects::Objects
