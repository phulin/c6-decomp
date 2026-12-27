#pragma once

#include "Libraries.hpp"

namespace GameCore::Diplomacy::Deal::Item { class Instance; }

namespace GameCore::Diplomacy::Deal::Item {

using CreateFunc = GameCore::Diplomacy::Deal::Item::Instance *();

} // namespace GameCore::Diplomacy::Deal::Item
