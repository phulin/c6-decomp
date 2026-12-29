#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22d8d70
inline uint32 GreatWork::GetTypeHash() const {
    return m_GreatWorkTypeHash;
}

// Linux XP2 RVA 0x26d7520
inline const BuildingReferenceCollection & GreatWork::GetBuildingCollection() const {
    return m_BuildingCollection;
}

// Linux XP2 RVA 0x203b8f0
inline const GreatWorkObjectType * GreatWork::GetGreatWorkObjectReference() const { return m_GreatWorkObjectReference; }

// Linux XP2 RVA 0x20591c0
inline const GreatPersonIndividual * GreatWork::GetGreatPersonReference() const { return m_GreatPersonReference; }

// Linux XP2 RVA 0x2059230
inline const Era * GreatWork::GetEraReference() const { return m_EraReference; }

// Linux XP2 RVA 0x20592c0
inline const GreatWork_YieldChangeReferenceCollection & GreatWork::GetYieldChanges() const {
    return m_YieldChanges;
}

// Linux XP2 RVA 0x2059310
inline int32 GreatWork::GetTourism() const {
    return m_Tourism;
}

// Linux XP2 RVA 0x264cd00
inline uint32 GreatWork::GetGreatWorkObjectTypeHash() const {
    return m_GreatWorkObjectTypeHash;
}

} // namespace GameCore::Definition
