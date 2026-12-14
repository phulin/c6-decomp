#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Game {

class Culture : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x21dffe0
    // DWARF: eastl::vector<GameCore::CivicTypes, eastl::allocator>::const_iterator begin() const;
    xp2::Type<"eastl::vector<GameCore::CivicTypes, eastl::allocator>::const_iterator"> begin() const;
    // XP2 declaration 0x21dfff0
    // DWARF: eastl::vector<GameCore::CivicTypes, eastl::allocator>::const_iterator end() const;
    xp2::Type<"eastl::vector<GameCore::CivicTypes, eastl::allocator>::const_iterator"> end() const;
    // XP2 declaration 0x27467b0
    const GameCore::Game::CivicList & GetActiveCivics() const;
    // XP2 declaration 0x2977380
    static GameCore::Game::Culture * CreateComponent();
    // XP2 declaration 0x2977850
    // XP2 declaration 0x29778b0
    virtual ~Culture();
private:
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Game::Culture>"> m_syncArchive;  // 0x18
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Game::CivicNode, eastl::allocator>, GameCore::Game::Culture>"> m_vCivicNodes;  // 0xb0
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::CivicTypes, eastl::allocator>, GameCore::Game::Culture>"> m_vActiveCivics;  // 0xe0
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Game::GreatWork, eastl::allocator>, GameCore::Game::Culture>"> m_kGreatWorks;  // 0x110
    GameCore::Game::CivicList m_vEmptyPrereqList;  // 0x140
};

} // namespace xp2::GameCore::Game
