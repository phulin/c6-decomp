#pragma once

#include "Libraries.hpp"

namespace GameCore::Diplomacy::Deal { class Instance; }

namespace GameCore::Diplomacy::Deal {

using DealRef = std::unique_ptr<GameCore::Diplomacy::Deal::Instance, std::default_delete<GameCore::Diplomacy::Deal::Instance> >;

} // namespace GameCore::Diplomacy::Deal
