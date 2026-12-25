#include "GameCore/Cache/Player/Manager.hpp"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27228b0
bool Manager::ObserverCanSeePlayer(PlayerTypes ePlayer) const {
    return GetLocalObserver() == ePlayer || GetLocalObserver() == static_cast<PlayerTypes>(1000);
}

} // namespace GameCore::Cache::Player
