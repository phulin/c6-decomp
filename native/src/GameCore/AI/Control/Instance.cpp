#include "GameCore/AI/Control/Instance.hpp"
#include "GameCore/AI/Control/Callbacks.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2020dd0
void GameCore::AI::Control::Instance::MarkForDestroy() {
    this->m_destroy = true;
}

// Linux XP2 RVA 0x2020df0
bool GameCore::AI::Control::Instance::ShouldDestroy() const {
    return m_destroy;
}
