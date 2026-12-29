#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameCulture.parts/GameCulture.auto.inl"
#include "Reconstruction/inc/GameCore/Cache/Game/Functions.hpp"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.parts/ICvUnknown.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameCulture.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameCulture.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88000
int GameCulture::GetCivicCost(GameCore::CivicTypes eCivic) const {
    if (m_pkGameCulture) return m_pkGameCulture->GetCivicCost(eCivic, true);
    if (m_pkCacheGameCulture) return m_pkCacheGameCulture->GetCivicCost(eCivic);
    return 0;
}

// Linux XP2 RVA 0x2c87fd0
uint GameCulture::GetNumCivics() const {
    if (m_pkGameCulture) return m_pkGameCulture->GetNumCivics();
    if (m_pkCacheGameCulture) return m_pkCacheGameCulture->GetNumCivics();
    return 0;
}

// Linux XP2 RVA 0x2c87fa0
bool GameCulture::HasCivic(GameCore::CivicTypes eCivic) const {
    if (m_pkGameCulture) return m_pkGameCulture->HasCivic(eCivic);
    if (m_pkCacheGameCulture) return m_pkCacheGameCulture->HasCivic(eCivic);
    return false;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c87f90
void GameCulture::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c87f30
void * GameCulture::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::IGameCulture1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c87ef0
GameCulture::GameCulture(const GameCore::Cache::Game::Culture & kCacheGameCulture) {
    m_uiRefCount = 1;
    m_pkGameCulture = nullptr;
    m_pkCacheGameCulture = &kCacheGameCulture;
}

// Linux XP2 RVA 0x2c88190
unsigned int GameCulture::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c880d0
int GameCulture::GetCivicPrerequisites(GameCore::CivicTypes eCivic, GameCore::Interfaces::CivicList * pkOuput) const {
    if (m_pkGameCulture) {
        const auto& prerequisites = m_pkGameCulture->GetCivicPrerequisites(eCivic);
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
