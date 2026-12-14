#pragma once

#include "GameCore/Definition/Repository.hpp"

namespace c6::research { struct GameTechs; }
namespace c6::civics { struct GameCulture; }

namespace c6::test {
std::unique_ptr<GameCore::Definition::Repository> stock_catalog(
    const char* path, research::GameTechs& techs, civics::GameCulture& culture);
}
