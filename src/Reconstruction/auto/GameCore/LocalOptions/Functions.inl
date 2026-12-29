#pragma once
#include "Reconstruction/inc/GameCore/LocalOptions/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
namespace GameCore::LocalOptions {
inline const MapType& GetLocalOptions() {
    return Context::Globals::GetEngineUtility()->GetLocalOptions();
}
}
