#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Game {

class Religion : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x2a15cf0
    static GameCore::Game::Religion * CreateComponent();
    // XP2 declaration 0x2a15f30
    // XP2 declaration 0x2a15f80
    virtual ~Religion();
    // XP2 declaration 0x2a16e70
    bool HasBeenFounded(GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x2a170a0
    bool IsTooManyForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const;
private:
    // XP2 declaration 0x2a17120
    int GetNumBeliefsOfClass(unsigned int uiClassHash, GameCore::ReligionTypes eReligion) const;
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"const uint"> GAME_RELIGION;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Game::Religion>"> m_syncArchive;  // 0x18
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Game::ReligionData, eastl::allocator>, GameCore::Game::Religion>"> m_kReligions;  // 0xb0
    xp2::Type<"FAutoVariable<int, GameCore::Game::Religion>"> m_iMinimumFaithForNextPantheon;  // 0xe0
    xp2::Type<"FAutoVariable<int, GameCore::Game::Religion>"> m_nextPantheonFounder;  // 0xf8
};

} // namespace xp2::GameCore::Game
