#pragma once
#include "GameCore/LocalOptions/Functions.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
namespace GameCore::LocalOptions {
inline const MapType& GetLocalOptions() {
    return Context::Globals::GetEngineUtility()->GetLocalOptions();
}
}
