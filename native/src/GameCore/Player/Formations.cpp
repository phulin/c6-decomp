#include "GameCore/Player/Formations.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b04df0
void Formations::Reset() { m_kFormations.Clear(); }

// Linux XP2 RVA 0x2b04e10
void Formations::Uninitialize() { Reset(); }

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2b04de0
Formations::~Formations() = default;

} // namespace GameCore::Player
