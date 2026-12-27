#pragma once

#include "Libraries.hpp"

namespace GameCore::Diplomacy::Action { class Instance; }

#include "GameCore/Diplomacy/Action/Types/Type.hpp"

namespace GameCore::Diplomacy {

using ActionCreatorFunc = GameCore::Diplomacy::Action::Instance *(GameCore::Diplomacy::Action::Types::Type);

} // namespace GameCore::Diplomacy
