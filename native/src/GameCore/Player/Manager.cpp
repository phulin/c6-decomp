#include "GameCore/Player/Manager.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/InitializationParameters.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2667940
bool Manager::ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const {
    const auto observer = GetLocalObserver();
    return observer == ePlayer || static_cast<int>(observer) == 1000;
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2667930
GameCore::PlayerTypes Manager::GetLocalObserver() const {
    return m_eLocalObserver;
}

// Linux XP2 RVA 0x2b52d80
void Manager::InitializeLocalObserver(GameCore::PlayerTypes ePlayer) {
    m_eLocalObserver = ePlayer;
}

} // namespace GameCore::Player
