#include "GameCore/TechTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Interfaces/TechList.hpp"
#include "GameCore/Cache/Game/Techs.hpp"
#include "GameCore/Game/Techs.hpp"
#include "GameCore/Exports/GameTechs.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c89450
uint GameTechs::GetNumTechs() const {
    if (m_pkGameTechs) return m_pkGameTechs->GetNumTechs();
    if (m_pkCacheGameTechs) return m_pkCacheGameTechs->GetNumTechs();
    return 0;
}

// Linux XP2 RVA 0x2c89480
int GameTechs::GetTechCost(GameCore::TechTypes eTech) const {
    if (m_pkGameTechs) return m_pkGameTechs->GetTechCost(eTech, true);
    if (m_pkCacheGameTechs) return m_pkCacheGameTechs->GetTechCost(eTech);
    return 0;
}

// Linux XP2 RVA 0x2c89420
bool GameTechs::HasTech(GameCore::TechTypes eTech) const {
    if (m_pkGameTechs) return m_pkGameTechs->HasTech(eTech);
    if (m_pkCacheGameTechs) return m_pkCacheGameTechs->HasTech(eTech);
    return false;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c89410
void GameTechs::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports
