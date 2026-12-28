#include "GameCore/Definition/CivilizationCitizenNames.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Context/Instance.inl"
#include "Types/Vector.inl"
#include <cstring>
#include "AutoVariable/Functions.hpp"
#include "AutoVariableString.hpp"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "String/BasicT.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/NameManager.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "au/GameCore/Player/NameManager.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b55220
int NameManager::GetNextCitizenNameIndex(Random::RandomNumberDelegate* rndFcn, DiplomaticSourceTypes eSourceType) {
    String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> name;
    const auto& config = Context::Globals::GetContext()->GetConfiguration();
    const auto type = config.GetPlayerConfiguration(uint(m_pPlayer->GetID())).GetCivilizationTypeID();
    const auto& kCivs = Definitions::GetCivilizationDefinitions();
    const auto* const civilization = kCivs.Find(uint(type));
    const auto& names = civilization->GetCitizenNameCollection();
    int usage = 0;
    bool found = false;
    Utilities::WeightedVector<int, 50> candidates;
    uint count = names.GetCount();
    if (!count) return -1;

    count = count < m_aiCitizenNameUsageCount.get().size() ? count : m_aiCitizenNameUsageCount.get().size();
    while (!found) {
        for (uint i = 0; i < count; ++i) {
            if (m_aiCitizenNameUsageCount.get()[i] == usage) {
                if (eSourceType == DiplomaticSourceTypes::DIPLO_SOURCE_ALL_NAMES ||
                    (eSourceType == DiplomaticSourceTypes::DIPLO_SOURCE_FEMALE_ONLY && names.At(i)->IsFemale()) ||
                    (eSourceType == DiplomaticSourceTypes::DIPLO_SOURCE_MALE_ONLY && !names.At(i)->IsFemale()) ||
                    (eSourceType == DiplomaticSourceTypes::DIPLO_SOURCE_FEMALE_ANCIENT &&
                     names.At(i)->IsFemale() && !names.At(i)->IsModern()) ||
                    (eSourceType == DiplomaticSourceTypes::DIPLO_SOURCE_MALE_ANCIENT &&
                     !names.At(i)->IsFemale() && !names.At(i)->IsModern()) ||
                    (eSourceType == DiplomaticSourceTypes::DIPLO_SOURCE_FEMALE_MODERN &&
                     names.At(i)->IsFemale() && names.At(i)->IsModern()) ||
                    (eSourceType == DiplomaticSourceTypes::DIPLO_SOURCE_MALE_MODERN &&
                     !names.At(i)->IsFemale() && names.At(i)->IsModern())) {
                    candidates.push_back(static_cast<int>(i), 1);
                    found = true;
                }
            }
        }
        if (!found) ++usage;
    }
    if (candidates.size() > 0) {
        const int result = candidates.ChooseByWeight(rndFcn, "Choosing a Citizen Name");
        ++m_aiCitizenNameUsageCount.edit()[result];
        return result;
    }
    return -1;
}

// Linux XP2 RVA 0x2b550f0
NameManager::NameManager(Instance* pPlayer)
    : m_syncArchive(*this, "PlayerNameManager", AutoVariable::GetSyncManager()),
      m_aiCitizenNameUsageCount("m_aiCitizenNameUsageCount", m_syncArchive) {
    m_pPlayer = pPlayer;
}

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
    const auto& defs = Definitions::GetCivilizationDefinitions();
    const auto* civ = defs.Find(uint(type));
    if (!civ || !m_pPlayer->IsMajor()) return;
    const uint count = civ->GetCitizenNameCollection().GetCount();
    const uint used = m_aiCitizenNameUsageCount.get().size();
    if (used < count) m_aiCitizenNameUsageCount.edit().push_back_copy(0, count - used);
}

// Linux XP2 RVA 0x2b55510
const char* NameManager::GetNextCitizenName(Random::RandomNumberDelegate* rndFcn, DiplomaticSourceTypes eSourceType) {
    const int index = GetNextCitizenNameIndex(rndFcn, eSourceType);
    if (index < 0) return "";
    return GetCitizenNameFromIndex(index);
}

// Linux XP2 RVA 0x2b55540
const char * NameManager::GetCitizenNameFromIndex(int iIndex) const {
    const auto& config = Context::Globals::GetContext()->GetConfiguration();
    const auto type = config.GetPlayerConfiguration(uint(m_pPlayer->GetID())).GetCivilizationTypeID();
    const auto& defs = Definitions::GetCivilizationDefinitions();
    const auto* civ = defs.Find(uint(type));
    const auto& names = civ->GetCitizenNameCollection();
    if (iIndex < 0 || iIndex >= int(names.GetCount())) return "";
    return names.At(iIndex)->GetCitizenName();
}

// Linux XP2 RVA 0x2b555d0
int NameManager::GetIndexFromCitizenName(const char * szName) const {
    const auto& definitions = Definitions::GetCivilizationDefinitions();
    const auto type = Context::Globals::GetConfiguration()->GetPlayerConfiguration(uint(m_pPlayer->GetID())).GetCivilizationTypeID();
    const auto& names = definitions.Find(uint(type))->GetCitizenNameCollection();
    for (int i = 0; i < int(names.GetCount()); ++i)
        if (std::strcmp(szName, names.At(i)->GetCitizenName()) == 0) return i;
    return -1;
}

} // namespace GameCore::Player

#include "AutoVariableBodies.hpp"
