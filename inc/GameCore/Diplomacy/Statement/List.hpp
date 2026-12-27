#pragma once

#include "Libraries.hpp"

namespace GameCore::Diplomacy::Statement { class Instance; }

namespace GameCore::Diplomacy::Statement {

using List = eastl::list<GameCore::Diplomacy::Statement::Instance *, eastl::allocator>;

} // namespace GameCore::Diplomacy::Statement
