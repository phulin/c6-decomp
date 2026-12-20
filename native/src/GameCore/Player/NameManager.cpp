#include "GameCore/Player/NameManager.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b55210
void NameManager::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
}

} // namespace GameCore::Player
