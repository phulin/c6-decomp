#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameTechs.parts/GameTechs.auto.inl"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.parts/ICvUnknown.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameTechs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameTechs.h"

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

// Linux XP2 RVA 0x2c89410
void GameTechs::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c893b0
void * GameTechs::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::IGameTechs1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c89330
GameTechs::GameTechs(const GameCore::Game::Techs & kGameTechs) {
    m_uiRefCount = 1;
    m_pkGameTechs = &kGameTechs;
    m_pkCacheGameTechs = nullptr;
}

// Linux XP2 RVA 0x2c89610
unsigned int GameTechs::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c89550
int GameTechs::GetTechPrerequisites(GameCore::TechTypes eTech, GameCore::Interfaces::TechList * pkOuput) const {
    if (m_pkGameTechs) {
        const auto& prerequisites = m_pkGameTechs->GetTechPrerequisites(eTech);
        if (pkOuput) {
            pkOuput->clear();
            pkOuput->reserve(prerequisites.size());
            for (auto prerequisite : prerequisites) pkOuput->push_back(prerequisite);
        }
        return static_cast<int>(prerequisites.size());
    }
    return 0;
}

} // namespace GameCore::Exports
