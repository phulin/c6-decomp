#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/Gossip/Occurrence.hpp"
#include "GameCore/Game/Gossip/OccurrenceList.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Gossip/OccurrenceList.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x29b6c60
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::OccurrenceList& items) {
    stream << static_cast<unsigned>(items.size());
    for (auto it = items.begin(); it != items.end(); ++it) {
        const auto* item = (*it).get();
        stream << static_cast<unsigned>(item->GetType());
        item->Write(stream);
    }
    return stream;
}

// Linux XP2 RVA 0x29b6d30
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::OccurrenceList& items) {
    unsigned count;
    stream >> count;
    auto& manager = GameCore::Game::Gossip::Manager::Edit();
    for (; count; --count) {
        unsigned type;
        stream >> type;
        auto* item = manager.CreateOccurrence(static_cast<GameCore::GossipTypes>(type));
        item->Read(stream);
        // XP2 constructs the shared_ptr from Occurrence*, whose vtable has no
        // destructor. Deleting a derived occurrence through this base is unsafe.
        const std::shared_ptr<GameCore::Game::Gossip::Occurrence> occurrence(item);
        items.push_back(occurrence);
    }
    return stream;
}

} // namespace Serialization
