#include "GameCore/Cache/PlayerReligion/EventStream/Entry.hpp"

namespace GameCore::Cache::PlayerReligion::EventStream {

// Linux XP2 RVA 0x27e6ae0
Entry::Entry()
    : m_FaithYield(true, {}, {}) {}

// Linux XP2 RVA 0x27e74f0
Entry::~Entry() = default;

} // namespace GameCore::Cache::PlayerReligion::EventStream
