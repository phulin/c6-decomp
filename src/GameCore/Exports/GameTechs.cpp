#include "auto/GameCore/Exports/GameTechs.inl"
#include "GameCore/Game/Functions.hpp"
#include "auto/GameCore/Interfaces/ICvUnknown.inl"
#include "auto/Types/Functions.inl"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/Interfaces/IGameTechs1.hpp"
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
