#include "GameCore/Cache/Barbarian/Manager.hpp"

namespace GameCore::Cache::Barbarian {

// Linux XP2 RVA 0x2708980
Manager::Manager() {}

// Linux XP2 RVA 0x2708990
Manager::~Manager() {}

// Linux XP2 RVA 0x27089a0
void Manager::Initialize(const GameCore::Barbarian::Manager*, bool) {}

// Linux XP2 RVA 0x27089b0
void Manager::Fill(const GameCore::Barbarian::Manager*, Values&, bool) {}

// Linux XP2 RVA 0x27089c0
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x27089d0
void Manager::Update(const GameCore::Barbarian::Manager*, bool, bool) {}

// Linux XP2 RVA 0x27089e0
void Manager::Check(const GameCore::Barbarian::Manager*, const Values&) {}

// Linux XP2 RVA 0x27089f0
void Manager::Update(const Values&) {}

// Linux XP2 RVA 0x2708a00
bool Manager::Values::operator==(const Values&) const { return true; }

} // namespace GameCore::Cache::Barbarian
