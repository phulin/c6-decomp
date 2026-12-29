#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline bool GameCore::Definition::Leader::IsIsBarbarianLeader() const {
    return m_IsBarbarianLeader;
}
inline uint32 GameCore::Definition::Leader::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline void GameCore::Definition::Leader::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Leader::SetIsIsBarbarianLeader(bool isBarbarianLeader) {
    this->m_IsBarbarianLeader = isBarbarianLeader;
}
inline void GameCore::Definition::Leader::SetSameSexPercentage(int32 sameSexPercentage) {
    this->m_SameSexPercentage = sameSexPercentage;
}
inline void GameCore::Definition::Leader::SetSceneLayers(int32 sceneLayers) {
    this->m_SceneLayers = sceneLayers;
}
inline int32 GameCore::Definition::Leader::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Leader::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Leader::GetTypeHash() const {
    return m_LeaderTypeHash;
}
inline uint32 GameCore::Definition::Leader::GetLeaderTypeHash() const {
    return m_LeaderTypeHash;
}
namespace GameCore::Definition {
inline const char * Leader::GetLeaderType() const { return m_LeaderType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Leader::GetOperationList() const {
    return m_OperationList.IsValid() ? m_OperationList.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Leader * Leader::GetInheritLeaderReference() const { return m_InheritLeaderReference; }
}
namespace GameCore::Definition {
inline void Leader::SetLeaderType(const char * leaderType) {
    if (leaderType) {
        m_LeaderType = leaderType;
        m_LeaderTypeHash = GameCore::Utilities::MakeHash(leaderType);
    } else {
        m_LeaderType.Empty();
        m_LeaderTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Leader::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline void Leader::SetSex(const char * sex) {
    if (sex) m_Sex = sex;
    else m_Sex.Empty();
}
}
namespace GameCore::Definition {
inline void Leader::SetInheritLeaderReference(const GameCore::Definition::Leader * inheritLeaderReference) { m_InheritLeaderReference = inheritLeaderReference; }
}
namespace GameCore::Definition {
inline void Leader::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Leader::GetTypeName() const { return m_LeaderType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Leader::GetSex() const { return m_Sex.c_str(); }
}
namespace GameCore::Definition {
inline const char * Leader::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
inline void Leader::SetCivilizationCollection(CivilizationReferenceCollection && civilizationCollection) {
    m_CivilizationCollection = std::move(civilizationCollection);
}
}
namespace GameCore::Definition {
inline void Leader::SetPreferredAgendaCollection(AgendaPreferredLeaderReferenceCollection && preferredAgendaCollection) {
    m_PreferredAgendaCollection = std::move(preferredAgendaCollection);
}
}
namespace GameCore::Definition {
inline const ReligionReferenceCollection & Leader::GetReligionCollection() const {
    return m_ReligionCollection;
}
}
namespace GameCore::Definition {
inline void Leader::SetReligionCollection(ReligionReferenceCollection && religionCollection) {
    m_ReligionCollection = std::move(religionCollection);
}
}
namespace GameCore::Definition {
inline void Leader::SetTraitCollection(TraitReferenceCollection && traitCollection) {
    m_TraitCollection = std::move(traitCollection);
}
}
