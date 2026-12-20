#include "GameCore/Unit/Commands/HeroRestoreUnitMoves.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d89d70
GameCore::Unit::Commands::HeroRestoreUnitMoves::ClassParameters * HeroRestoreUnitMoves::EditParameters(GameCore::SharedParameters::InstanceRef parameters) {
    return static_cast<ClassParameters*>(parameters.get());
}

} // namespace GameCore::Unit::Commands
