#pragma once

#include "Libraries.hpp"

namespace GameCore::Game { class Instance; }
namespace GameEffects { class IModifierObject; }
namespace GameEffects { class IModifierObjectInterface; }

#include "GameEffects/GameSubType.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/ModifierObjectTypeId.hpp"
#include "GameEffects/Objects/ModifierObject.hpp"

namespace GameEffects::Objects {

class Game : public GameEffects::Objects::ModifierObject, public GameEffects::IGameInterface {
    GameEffects::GameSubType m_SubType;
    int32_t m_SubValue;
public:
    // XP2 declaration 0x23eb610
    Game(GameEffects::GameSubType subType, int32_t subValue);
    // XP2 declaration 0x23eb660
    virtual ~Game() = default;
    // XP2 declaration 0x23eb680
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;
    // XP2 declaration 0x23eb6a0
    virtual GameEffects::ModifierObjectReference GetPrimaryObject();
    // XP2 declaration 0x23eb740
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);
    // XP2 declaration 0x23eb7d0
    virtual std::string ToString() const;
    // XP2 declaration 0x23eb920
    virtual bool IsTemporary() const;
    // XP2 declaration 0x23eb6c0
    virtual std::string GetTypeName() const;
    // XP2 declaration 0x23eb700
    virtual std::string GetName() const;
    // XP2 declaration 0x23eb810
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23eb8b0
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23eb930
    GameEffects::GameSubType GetGameSubType() const;
    // XP2 declaration 0x23eb940
    int32_t GetGameSubValue() const;
    // XP2 declaration 0x23eb950
    virtual GameCore::Game::Instance * EditGame();
    // XP2 declaration 0x23eb970
    virtual const GameCore::Game::Instance * GetGame() const;
};

} // namespace GameEffects::Objects
