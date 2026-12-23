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
#include "GameCore/Definition/CivilizationCitizenName.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "String/BasicT.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/NameManager.hpp"

namespace GameCore::Player {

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
    const auto* civ = Definitions::GetCivilizationDefinitions().Find(uint(type));
    if (!civ || !m_pPlayer->IsMajor()) return;
    const uint count = civ->GetCitizenNameCollection().GetCount();
    const uint used = m_aiCitizenNameUsageCount.get().size();
    if (count > used) m_aiCitizenNameUsageCount.edit().push_back_copy(0, count - used);
}

// Linux XP2 RVA 0x2b55220
int NameManager::GetNextCitizenNameIndex(Random::RandomNumberDelegate* rndFcn, DiplomaticSourceTypes eSourceType) {
    String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> name;
    const auto& config = Context::Globals::GetContext()->GetConfiguration();
    const auto type = config.GetPlayerConfiguration(uint(m_pPlayer->GetID())).GetCivilizationTypeID();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(uint(type));
    const auto& names = civilization->GetCitizenNameCollection();
    Utilities::WeightedVector<int, 50> candidates;
    const uint nameCount = names.GetCount();
    int result = -1;
    if (nameCount != 0) {
        const auto& usageCounts = m_aiCitizenNameUsageCount.get();
        uint count;
        if (nameCount < usageCounts.size()) count = nameCount;
        else count = usageCounts.size();
        bool found = false;
        const int sourceType = static_cast<int>(eSourceType);
        int usage = 0;
        do {
            for (uint i = 0; i < count; ++i) {
                if (usageCounts[i] != usage) continue;

                switch (static_cast<DiplomaticSourceTypes>(sourceType)) {
                case DiplomaticSourceTypes::DIPLO_SOURCE_ALL_NAMES:
                    goto pushName;
                case DiplomaticSourceTypes::DIPLO_SOURCE_FEMALE_ONLY:
                    if (!names.At(i)->IsFemale()) break;
                    goto pushName;
                case DiplomaticSourceTypes::DIPLO_SOURCE_MALE_ONLY:
                    if (names.At(i)->IsFemale()) break;
                    goto pushName;
                case DiplomaticSourceTypes::DIPLO_SOURCE_FEMALE_ANCIENT:
                    if (!names.At(i)->IsFemale()) break;
                    if (names.At(i)->IsModern()) break;
                    goto pushName;
                case DiplomaticSourceTypes::DIPLO_SOURCE_MALE_ANCIENT:
                    if (names.At(i)->IsFemale()) break;
                    if (names.At(i)->IsModern()) break;
                    goto pushName;
                case DiplomaticSourceTypes::DIPLO_SOURCE_FEMALE_MODERN:
                    if (!names.At(i)->IsFemale()) break;
                    if (!names.At(i)->IsModern()) break;
                    goto pushName;
                case DiplomaticSourceTypes::DIPLO_SOURCE_MALE_MODERN:
                    if (names.At(i)->IsFemale()) break;
                    if (!names.At(i)->IsModern()) break;
                    goto pushName;
                default:
                    break;
                }
                continue;

            pushName:
                candidates.push_back(static_cast<int>(i), 1);
                found = true;
            }
            usage += !found;
        } while (!found);
        if (candidates.size() > 0) {
            result = candidates.ChooseByWeight(rndFcn, "Choosing a Citizen Name");
            ++m_aiCitizenNameUsageCount.edit()[result];
        }
    }
    return result;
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
        if (std::strcmp(szName, names.At(i)->GetCitizenName()) == 0) return i;
    return -1;
}

} // namespace GameCore::Player
