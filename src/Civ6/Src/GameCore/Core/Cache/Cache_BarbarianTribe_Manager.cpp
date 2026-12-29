#include "Civ6/Src/GameCore/Core/Cache/Cache_BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_BarbarianTribe_Manager.inl"

namespace GameCore::Cache::Barbarian {

// Linux XP2 RVA 0x2708a00
bool Manager::Values::operator==(const Values&) const { return true; }

// Linux XP2 RVA 0x27089a0
void Manager::Initialize(const GameCore::Barbarian::Manager*, bool) {}

// Linux XP2 RVA 0x27089b0
void Manager::Fill(const GameCore::Barbarian::Manager*, Values&, bool) {}

// Linux XP2 RVA 0x27089c0
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x27089e0
void Manager::Check(const GameCore::Barbarian::Manager*, const Values&) {}

} // namespace GameCore::Cache::Barbarian
