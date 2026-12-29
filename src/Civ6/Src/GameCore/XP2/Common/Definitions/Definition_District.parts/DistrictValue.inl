#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d57f0
inline const District_AdjacencyReferenceCollection & District::GetAdjacencyYieldChanges() const {
    return m_AdjacencyYieldChanges;
}

// Linux XP2 RVA 0x21d58d0
inline bool District::IsAqueduct() const {
    return m_Aqueduct;
}

// Linux XP2 RVA 0x21d58e0
inline int32 District::GetAppeal() const {
    return m_Appeal;
}

// Linux XP2 RVA 0x200dd20
inline uint32 District::GetMilitaryDomainHash() const {
    return m_MilitaryDomainHash;
}

// Linux XP2 RVA 0x20dd970
inline const BuildingReferenceCollection & District::GetBuildingCollectionReference() const {
    return m_BuildingCollectionReference;
}

// Linux XP2 RVA 0x21d5920
inline const District_GreatPersonPointReferenceCollection & District::GetGreatPersonPointsReference() const {
    return m_GreatPersonPointsReference;
}

// Linux XP2 RVA 0x21d5970
inline int32 District::GetHousing() const {
    return m_Housing;
}

// Linux XP2 RVA 0x21d5a50
inline const ProjectReferenceCollection & District::GetProjectCollection() const {
    return m_ProjectCollection;
}

// Linux XP2 RVA 0x284bfa0
inline int32 District::GetEntertainment() const {
    return m_Entertainment;
}

} // namespace GameCore::Definition
