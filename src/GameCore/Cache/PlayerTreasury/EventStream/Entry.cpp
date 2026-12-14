#include "GameCore/Cache/PlayerTreasury/EventStream/Entry.hpp"

namespace GameCore::Cache::PlayerTreasury::EventStream {

// Linux XP2 RVA 0x27f2090
Entry::Entry()
    : m_GoldYield(true, {}, {}), m_TotalMaintenance(true, {}, {}) {}

// Linux XP2 RVA 0x27f2ae0
Entry::~Entry() = default;

} // namespace GameCore::Cache::PlayerTreasury::EventStream
