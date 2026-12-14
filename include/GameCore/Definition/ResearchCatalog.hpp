#pragma once

#include "GameCore/Player/Culture.hpp"
#include "GameCore/Game/GlobalParameters.hpp"

namespace c6::research {

// Install both sets of definitions before graph construction or stream loading.
// Throws on invalid input or a populated graph. No game state changes on failure.
void LoadResearchCatalog(const std::filesystem::path&, GameTechs&, civics::GameCulture&);

} // namespace c6::research
