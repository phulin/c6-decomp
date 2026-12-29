#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.parts/WeightedVector.inl"
#include "au/GameCore/Utilities/WeightedVector.cpp.h"

namespace GameCore::Utilities {

// Linux XP2 RVA 0x2708f60
template WeightedVector<PlayerTypes, 1>::const_iterator WeightedVector<PlayerTypes, 1>::begin() const;

// Linux XP2 RVA 0x2708f80
template WeightedVector<PlayerTypes, 1>::WeightedElement::WeightedElement(const WeightedElement&);

} // namespace GameCore::Utilities
