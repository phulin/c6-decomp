#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class Instance; }
namespace GameEffects { class IModifierObject; }
namespace GameEffects { class IModifierObjectInterface; }

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Objects_ModifierObject.h"

namespace GameEffects::Objects {

class Game final : public GameEffects::Objects::ModifierObject, public GameEffects::IGameInterface {
    GameEffects::GameSubType m_SubType;
    int32_t m_SubValue;
public:
    // XP2 declaration 0x23eb610
    Game(GameEffects::GameSubType subType, int32_t subValue);
    // XP2 declaration 0x23eb660
    virtual ~Game() {}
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

namespace GameEffects::Objects {
}
namespace GameEffects::Objects {
inline Game::Game(GameEffects::GameSubType subType, int32_t subValue)
    : m_SubType(subType), m_SubValue(subValue) {}
}
namespace GameEffects::Objects {
inline int32_t Game::GetGameSubValue() const {
    return m_SubValue;
}
}
inline GameEffects::GameSubType GameEffects::Objects::Game::GetGameSubType() const { return m_SubType; }
