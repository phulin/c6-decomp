#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class Instance; }
namespace GameEffects { class IModifierObject; }
namespace GameEffects { class IModifierObjectInterface; }

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Objects_ModifierObject.h"

namespace GameEffects::Objects {

class Congress final : public GameEffects::Objects::ModifierObject, public GameEffects::IGameInterface {
public:
    // XP2 declaration 0x23e99c0
    Congress() = default;
    // XP2 declaration 0x23e9a00
    virtual ~Congress() {}
    // XP2 declaration 0x23e9a20
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;
    // XP2 declaration 0x23e9ac0
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);
    // XP2 declaration 0x23e9b50
    virtual std::string ToString() const;
    // XP2 declaration 0x23e9c90
    virtual bool IsTemporary() const;
    // XP2 declaration 0x23e9a40
    virtual std::string GetTypeName() const;
    // XP2 declaration 0x23e9a80
    virtual std::string GetName() const;
    // XP2 declaration 0x23e9ca0
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23e9d10
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23e9d40
    virtual GameCore::Game::Instance * EditGame();
    // XP2 declaration 0x23e9d60
    virtual const GameCore::Game::Instance * GetGame() const;
};

} // namespace GameEffects::Objects

namespace GameEffects::Objects {
}
namespace GameEffects::Objects {
}
