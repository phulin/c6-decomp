#include "GameCore/Unit/Commands/XP2/NameUnit.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/RockBand.hpp"

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d937f0
GameCore::Unit::Commands::XP2::NameUnit * NameUnit::Create() { return new NameUnit(); }

// Linux XP2 RVA 0x2d93860
NameUnit::NameUnit() = default;

} // namespace GameCore::Unit::Commands::XP2
