#include "GameCore/Unit/Commands/HeroKillWeakerUnit.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d87ed0
GameCore::Unit::Commands::HeroKillWeakerUnit::ClassParameters * HeroKillWeakerUnit::EditParameters(GameCore::SharedParameters::InstanceRef parameters) {
    return static_cast<ClassParameters*>(parameters.get());
}

} // namespace GameCore::Unit::Commands
