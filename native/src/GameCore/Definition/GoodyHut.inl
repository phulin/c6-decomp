#pragma once

#include "GameCore/Definition/GoodyHut.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2b07a10
inline const Improvement * GoodyHut::GetImprovementReference() const { return m_ImprovementReference; }

// Linux XP2 RVA 0x2b07a20
inline int32 GoodyHut::GetWeight() const {
    return m_Weight;
}

// Linux XP2 RVA 0x2b07a30
inline const GoodyHutSubTypeReferenceCollection & GoodyHut::GetSubTypeGoodyHutCollection() const {
    return m_SubTypeGoodyHutCollection;
}

} // namespace GameCore::Definition
