#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
namespace GameCore::Unit {
inline void Archaeology::SetCanExtractSeaArtifacts(bool bNewValue) {
    m_kVariants.m_bCanExtractSeaArtifacts = bNewValue;
}
}
namespace GameCore::Unit {
inline GreatWorkListIndex Archaeology::GetGreatWorkIndex() const {
    return m_kVariants.m_iGreatWorkIndex;
}
}
namespace GameCore::Unit {
inline bool Archaeology::IsChoosingArtifact() const {
    return m_kVariants.m_bChoosingArtifact;
}
}
namespace GameCore::Unit {
inline BuildingTypes Archaeology::GetHomeBuilding() const {
    return m_kVariants.m_eHomeBuilding;
}
}
namespace GameCore::Unit {
inline void Archaeology::SetArtifactIndex(int iValue) {
    m_kVariants.m_iArtifactIndex = iValue;
}
}
namespace GameCore::Unit {
inline void Archaeology::SetGreatWorkIndex(GreatWorkListIndex iValue) {
    m_kVariants.m_iGreatWorkIndex = iValue;
}
}
namespace GameCore::Unit {
inline void Archaeology::SetChoosingArtifact(bool bNewValue) {
    m_kVariants.m_bChoosingArtifact = bNewValue;
}
}
namespace GameCore::Unit {
inline int Archaeology::GetArtifactIndex() const {
    return m_kVariants.m_iArtifactIndex;
}
}
namespace GameCore::Unit {
inline void Archaeology::SetHomeCityID(IDType iValue) {
    m_kVariants.m_kHomeCityID = iValue;
}
}
namespace GameCore::Unit {
inline void Archaeology::SetHomeBuilding(BuildingTypes eNewValue) {
    m_kVariants.m_eHomeBuilding = eNewValue;
    SetHomeCityCallback();
}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Unit {
inline Archaeology& Archaeology::operator=(Archaeology && rhs) = default;
}
namespace GameCore::Unit {
inline AutoVariableString Archaeology::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_kHomeCityID: %i m_eHomeBuilding: %i m_iArtifactIndex: %i m_iGreatWorkIndex: %i m_bCanExtractSeaArtifacts: %i: m_bChoosingArtifact: %i",
        m_kVariants.m_kHomeCityID, m_kVariants.m_eHomeBuilding, m_kVariants.m_iArtifactIndex,
        m_kVariants.m_iGreatWorkIndex, m_kVariants.m_bCanExtractSeaArtifacts,
        m_kVariants.m_bChoosingArtifact);
    return text;
}
}

namespace GameCore::Unit {

// Linux XP2 RVA 0x203b770
inline IDType Archaeology::GetHomeCityID() const {
    return m_kVariants.m_kHomeCityID;
}

// Linux XP2 RVA 0x203b7a0
inline bool Archaeology::IsCanExtractSeaArtifacts() const {
    return m_kVariants.m_bCanExtractSeaArtifacts;
}

} // namespace GameCore::Unit
