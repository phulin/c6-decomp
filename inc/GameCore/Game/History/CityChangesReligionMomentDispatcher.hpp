#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }

#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"
#include "GameCore/ReligionTypes.hpp"

namespace GameCore::Game::History {

class CityChangesReligionMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed5f0
    virtual ~CityChangesReligionMomentDispatcher() = default;
    // XP2 declaration 0x29e48a0
    virtual bool Initialize();
    // XP2 declaration 0x29e4910
    virtual void OnSignal(const GameCore::City::Instance * pkCity, GameCore::ReligionTypes eOldReligion, GameCore::ReligionTypes eNewReligion);
};

} // namespace GameCore::Game::History
