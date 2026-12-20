#include "GameCore/AI/FlavorManager.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "Simulation/CityAIStream.hpp"
#include "Simulation/Components/Context.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ba600
void FlavorManager::Write(Serialization::OStream& stream) const {
    if (!m_pPlayer) throw std::logic_error("unbound flavor manager");
    Serialization::CityAI::put(stream.bytes, 1u, m_pPlayer->GetID());
    Serialization::CityAI::writeValues(stream.bytes, m_activeFlavor.m_value);
    Serialization::CityAI::writeValues(stream.bytes, m_personalityFlavor.m_value);
}

// Linux XP2 RVA 0x20ba680
void FlavorManager::Read(Serialization::IStream& stream) {
    Serialization::CityAI::version(stream.bytes, 1);
    int id;
    Serialization::CityAI::get(stream.bytes, id);
    if (unsigned(id) >= 64) throw std::invalid_argument("invalid flavor player");
    auto& player = Context::Globals::GetPlayer(PlayerTypes{id});
    if (!player.game || player.GetID() != id || (m_pPlayer && m_pPlayer != &player))
        throw std::invalid_argument("foreign flavor player");
    m_pPlayer = &player;
    Serialization::CityAI::readValues(stream.bytes, m_activeFlavor.edit());
    Serialization::CityAI::readValues(stream.bytes, m_personalityFlavor.edit());
}

// Linux XP2 RVA 0x20ba6e0
FlavorManager::FlavorManager()
    : m_syncArchive(*this, "AI::Economic", Simulation::Components::CurrentArchiveSync()),
      m_pPlayer(nullptr), m_personalityFlavor("m_personalityFlavor", m_syncArchive),
      m_activeFlavor("m_activeFlavor", m_syncArchive) {}

// Linux XP2 RVA 0x20ba7d0
FlavorManager::~FlavorManager() = default;

} // namespace GameCore::AI

namespace Serialization {

// Linux XP2 RVA 0x20ba5e0
OStream& operator<<(OStream& stream, const GameCore::AI::FlavorManager& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x20ba660
IStream& operator>>(IStream& stream, GameCore::AI::FlavorManager& value) {
    value.Read(stream);
    return stream;
}

} // namespace Serialization
