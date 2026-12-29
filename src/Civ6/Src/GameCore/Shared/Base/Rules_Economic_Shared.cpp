#include "Civ6/Src/GameCore/Shared/Base/Rules_Economic_Shared.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Rules/Economic/Shared/Instance.cpp.h"

namespace GameCore { extern YieldTypes YIELD_FAITH; }

namespace GameCore::Rules::Economic::Shared {

// Linux XP2 RVA 0x26ad840
GameCore::FixedPoint Instance::GetYieldOffsetFromFaith(GameCore::YieldTypes eYield,
                                                        const GameCore::City::Instance& kCity) {
    const GameCore::FixedPoint xModifier(kCity.GetYieldModifierFromFaithCity(eYield));
    if (eYield == GameCore::YIELD_FAITH || xModifier <= 0) return GameCore::FixedPoint(0);
    const GameCore::FixedPoint offset =
        kCity.CalculateYield(GameCore::YIELD_FAITH, false).Value() * xModifier /
        GameCore::FixedPoint(100);
    return offset;
}

} // namespace GameCore::Rules::Economic::Shared
