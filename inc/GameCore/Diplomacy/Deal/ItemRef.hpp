#pragma once

#include "Libraries.hpp"

namespace GameCore::Diplomacy::Deal::Item { class Instance; }

namespace GameCore::Diplomacy::Deal {

using ItemRef = std::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >;

} // namespace GameCore::Diplomacy::Deal
