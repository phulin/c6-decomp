#pragma once
#include "GameCore/Reporting/Event/Functions.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Reporting/Value.inl"
#include "Localization/String.hpp"
#include "EASTL/vector.h"
namespace GameCore::Reporting::Event {
inline bool IsSuspended() {
    return Context::Globals::IsUnserializing();
}
}
