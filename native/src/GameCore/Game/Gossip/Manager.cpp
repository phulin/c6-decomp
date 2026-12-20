#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/Gossip/Occurrence.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "Localization/String.hpp"

namespace GameCore::Game::Gossip {

// Linux XP2 RVA 0x29b2c60
GameCore::Game::Gossip::Occurrence * Manager::CreateOccurrence(GameCore::GossipTypes type) {
    const auto it = m_kRegisteredHandlers.find(type);
    return it == m_kRegisteredHandlers.end() ? nullptr : it->second.m_pCreate();
}

} // namespace GameCore::Game::Gossip
