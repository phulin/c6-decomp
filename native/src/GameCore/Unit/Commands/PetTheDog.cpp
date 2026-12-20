#include "GameCore/Unit/Commands/PetTheDog.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8df10
GameCore::Unit::Commands::PetTheDog * PetTheDog::Create() { return new PetTheDog(); }

} // namespace GameCore::Unit::Commands
