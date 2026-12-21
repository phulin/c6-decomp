#include "Types/Vector.inl"
#include <cstring>
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/CivilizationCitizenName.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/NameManager.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b55210
void NameManager::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
}

// Linux XP2 RVA 0x2b551b0
void NameManager::Initialize() {
    const ComponentID id(m_pPlayer->GetID(), 0, ComponentID::PLAYER_CITYNAMEMANAGER);
    m_syncArchive.SetID(id.GetBits());
    m_aiCitizenNameUsageCount.edit().clear();
    PadNameUsageCount();
}

// Linux XP2 RVA 0x2b55040
void NameManager::PadNameUsageCount() {
    const auto& config = Context::Globals::GetContext()->GetConfiguration();
    const auto type = config.GetPlayerConfiguration(uint(m_pPlayer->GetID())).GetCivilizationTypeID();
    const auto* civ = Definitions::GetCivilizationDefinitions().Find(uint(type));
    if (!civ || !m_pPlayer->IsMajor()) return;
    const uint count = civ->GetCitizenNameCollection().GetCount();
    const uint used = m_aiCitizenNameUsageCount.get().size();
    if (count > used) m_aiCitizenNameUsageCount.edit().push_back_copy(0, count - used);
}

// Linux XP2 RVA 0x2b55540
const char * NameManager::GetCitizenNameFromIndex(int iIndex) const {
    const auto& config = Context::Globals::GetContext()->GetConfiguration();
    const auto type = config.GetPlayerConfiguration(uint(m_pPlayer->GetID())).GetCivilizationTypeID();
    const auto* civ = Definitions::GetCivilizationDefinitions().Find(uint(type));
    const auto& names = civ->GetCitizenNameCollection();
    if (iIndex < 0 || iIndex >= int(names.GetCount())) return "";
    return names.At(iIndex)->GetCitizenName();
}

// Linux XP2 RVA 0x2b555d0
int NameManager::GetIndexFromCitizenName(const char * szName) const {
    const auto& definitions = Definitions::GetCivilizationDefinitions();
    const auto* config = Context::Globals::GetConfiguration();
    const auto type = config->GetPlayerConfiguration(uint(m_pPlayer->GetID())).GetCivilizationTypeID();
    const auto& names = definitions.Find(uint(type))->GetCitizenNameCollection();
    for (int i = 0; i < int(names.GetCount()); ++i)
        if (std::strcmp(names.At(i)->GetCitizenName(), szName) == 0) return i;
    return -1;
}

} // namespace GameCore::Player
