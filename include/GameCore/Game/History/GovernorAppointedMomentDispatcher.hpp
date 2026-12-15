#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Governor { struct Instance; }

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29f2170 0x29ed7d0
class GovernorAppointedMomentDispatcher : public IHistoricMomentDispatcher {
public:
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    bool Initialize() override;
    virtual void OnSignal(const GameCore::Governor::Instance*) const;
};

} // namespace GameCore::Game::History
