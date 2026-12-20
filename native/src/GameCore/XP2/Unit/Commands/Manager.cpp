#include "GameCore/XP2/Unit/Commands/Manager.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Commands/PetTheDog.hpp"
#include "GameCore/Unit/Commands/XP2/NameUnit.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"

namespace GameCore::XP2::Unit::Commands {

// Linux XP2 RVA 0x2d7beb0
Manager::Manager() = default;

} // namespace GameCore::XP2::Unit::Commands
