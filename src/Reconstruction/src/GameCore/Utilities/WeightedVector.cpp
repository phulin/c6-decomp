#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Utilities {

// Linux XP2 RVA 0x2708f60
template WeightedVector<PlayerTypes, 1>::const_iterator WeightedVector<PlayerTypes, 1>::begin() const;

// Linux XP2 RVA 0x2708f80
template WeightedVector<PlayerTypes, 1>::WeightedElement::WeightedElement(const WeightedElement&);

} // namespace GameCore::Utilities
