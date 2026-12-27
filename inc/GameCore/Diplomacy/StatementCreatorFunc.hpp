#pragma once

#include "Libraries.hpp"

namespace GameCore::Diplomacy::Statement { class Instance; }

#include "GameCore/Diplomacy/Statement/Types/Type.hpp"

namespace GameCore::Diplomacy {

using StatementCreatorFunc = GameCore::Diplomacy::Statement::Instance *(GameCore::Diplomacy::Statement::Types::Type);

} // namespace GameCore::Diplomacy
