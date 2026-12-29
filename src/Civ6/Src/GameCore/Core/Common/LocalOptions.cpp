#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "Reconstruction/inc/GameCore/LocalOptions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "au/GameCore/LocalOptions/Functions.cpp.h"

namespace GameCore::LocalOptions {

// Linux XP2 RVA 0x2a415d0
const MapType& GetLocalOptions(uint uiKey) {
    return Context::Globals::GetEngineUtility()->GetLocalOptions(uiKey);
}

} // namespace GameCore::LocalOptions
