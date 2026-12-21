#include "GameEffects/Objects/ArtifactExtraction.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"

// Linux XP2 RVA 0x23729d0
bool GameEffects::Objects::ArtifactExtraction::IsFixedLocation() const {
    return true;
}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23728f0
GameCore::Game::Instance * ArtifactExtraction::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x2372910
const GameCore::Game::Instance * ArtifactExtraction::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23728e0
bool GameEffects::Objects::ArtifactExtraction::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23729f0
int ArtifactExtraction::GetRandomValue(int index) const {
    return static_cast<unsigned>(index) < 1 ? m_RandNumbers[index] : 100;
}

} // namespace GameEffects::Objects
