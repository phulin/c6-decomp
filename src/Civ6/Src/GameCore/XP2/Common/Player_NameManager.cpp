#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/Player/NameManager.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_NameManager = 2;

// Linux XP2 RVA 0x2b54eb0
OStream& operator<<(OStream& stream, const GameCore::Player::NameManager& value) {
    stream << CurrentVersion_Player_NameManager;
    const auto& usage = value.m_aiCitizenNameUsageCount.get();
    stream << static_cast<unsigned>(usage.size());
    WriteArray(stream, &usage.front(), usage.size());
    return stream;
}

// Linux XP2 RVA 0x2b54f20
IStream& operator>>(IStream& stream, GameCore::Player::NameManager& value) {
    value.m_aiCitizenNameUsageCount.edit().clear();
    int version = 0;
    stream >> version;
    int count = 0;
    if (version == 1) {
        stream >> count;
        ::Types::Vector<short, ::Types::LinearAlloc::Default<1, 0>> oldUsage;
        oldUsage.push_back_copy(0, count);
        ReadArray(stream, &oldUsage.front(), count);
    }
    stream >> count;
    value.m_aiCitizenNameUsageCount.edit().push_back_copy(0, count);
    ReadArray(stream, &value.m_aiCitizenNameUsageCount.edit().front(), count);
    value.PadNameUsageCount();
    return stream;
}

} // namespace Serialization

#include "Reconstruction/src/GameCore/Definition/CivilizationCitizenNames.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include <cstring>
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.parts/WeightedVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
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

#include "Reconstruction/inc/AutoVariableBodies.hpp"
