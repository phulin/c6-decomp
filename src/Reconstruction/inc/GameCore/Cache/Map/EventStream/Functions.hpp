#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::Map::EventStream {

// XP2 declaration 0x27bbd10
GameCore::PlayerTypes GetPlayerOrLocalObserver(const ::Data::TypedVariantMap * pkEventVariantMap);

} // namespace GameCore::Cache::Map::EventStream
