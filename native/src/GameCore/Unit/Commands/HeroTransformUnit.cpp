#include "GameCore/Unit/Commands/HeroTransformUnit.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "Localization/String.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8a8e0
GameCore::Unit::Commands::HeroTransformUnit::ClassParameters * HeroTransformUnit::EditParameters(GameCore::SharedParameters::InstanceRef parameters) {
    return static_cast<ClassParameters*>(parameters.get());
}

} // namespace GameCore::Unit::Commands
