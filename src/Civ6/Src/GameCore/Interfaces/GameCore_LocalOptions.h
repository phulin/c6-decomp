#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::LocalOptions::Category {

enum Type { Debugging = -1492586335, Performance = -72030551, };

} // namespace GameCore::LocalOptions::Category

namespace GameCore::LocalOptions {

enum Names { MaxThreads = 2126765924, MaxPathFinders = -1048450194, MaxTradePathFinders = -526941785, };

} // namespace GameCore::LocalOptions

namespace Data { class TypedVariantKeyedContainer; }

namespace GameCore::LocalOptions {

using MapType = ::Data::TypedVariantKeyedContainer;

} // namespace GameCore::LocalOptions

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::LocalOptions {

// XP2 declaration 0x2a415d0
const GameCore::LocalOptions::MapType & GetLocalOptions(uint uiKey);
// XP2 declaration 0x2a415b0
const GameCore::LocalOptions::MapType & GetLocalOptions();

} // namespace GameCore::LocalOptions
