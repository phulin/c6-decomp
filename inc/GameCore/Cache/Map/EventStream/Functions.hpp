#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }

#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Cache::Map::EventStream {

// XP2 declaration 0x27bbd10
GameCore::PlayerTypes GetPlayerOrLocalObserver(const ::Data::TypedVariantMap * pkEventVariantMap);

} // namespace GameCore::Cache::Map::EventStream
