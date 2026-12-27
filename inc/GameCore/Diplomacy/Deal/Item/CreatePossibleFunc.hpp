#pragma once

#include "Libraries.hpp"

namespace GameCore::Diplomacy::Deal { class Instance; }

#include "GameCore/Diplomacy/Deal/ItemArray.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Diplomacy::Deal::Item {

using CreatePossibleFunc = void (const GameCore::Diplomacy::Deal::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes, uint, ItemArray &);

} // namespace GameCore::Diplomacy::Deal::Item
