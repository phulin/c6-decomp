#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2194af0
inline bool Feature::IsNaturalWonder() const {
    return m_NaturalWonder;
}

// Linux XP2 RVA 0x1fe8250
inline uint32 Feature::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x20a11a0
inline uint32 Feature::GetFeatureTypeHash() const {
    return m_FeatureTypeHash;
}

// Linux XP2 RVA 0x1fe25e0
inline bool Feature::IsRemovable() const {
    return m_Removable;
}

// Linux XP2 RVA 0x21d6780
inline const Feature_RemoveReferenceCollection & Feature::GetFeatureRemoveCollection() const {
    return m_FeatureRemoveCollection;
}

} // namespace GameCore::Definition
