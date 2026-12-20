#include "GameCore/Unit/Commands/NameUnit.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8ca30
GameCore::Unit::Commands::NameUnit * NameUnit::Create() { return new NameUnit(); }

} // namespace GameCore::Unit::Commands
