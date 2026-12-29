#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy::Session { class Instance; }

namespace GameCore::Diplomacy {

using SessionList = std::list<std::unique_ptr<GameCore::Diplomacy::Session::Instance, std::default_delete<GameCore::Diplomacy::Session::Instance> >, std::allocator<std::unique_ptr<GameCore::Diplomacy::Session::Instance, std::default_delete<GameCore::Diplomacy::Session::Instance> > > >;

} // namespace GameCore::Diplomacy
