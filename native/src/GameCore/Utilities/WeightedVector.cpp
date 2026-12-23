#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Utilities/WeightedVector.inl"

namespace GameCore::Utilities {

// Linux XP2 RVA 0x2708f80
template WeightedVector<PlayerTypes, 1>::WeightedElement::WeightedElement(const WeightedElement&);

} // namespace GameCore::Utilities
