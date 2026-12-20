#include "GameCore/Unit/Commands/HeroBaseHandler.hpp"
#include "FixedPointT.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/HeroAreaDamageHeal.hpp"
#include "GameCore/Unit/Commands/HeroCompleteDistrict.hpp"
#include "GameCore/Unit/Commands/HeroCreateRandomResource.hpp"
#include "GameCore/Unit/Commands/HeroDestroyDevelopment.hpp"
#include "GameCore/Unit/Commands/HeroForceLevyMilitary.hpp"
#include "GameCore/Unit/Commands/HeroGrantEnvoy.hpp"
#include "GameCore/Unit/Commands/HeroGrantRandomTechBoost.hpp"
#include "GameCore/Unit/Commands/HeroKillWeakerUnit.hpp"
#include "GameCore/Unit/Commands/HeroNavalGoldRaid.hpp"
#include "GameCore/Unit/Commands/HeroResourceInspire.hpp"
#include "GameCore/Unit/Commands/HeroRestoreUnitMoves.hpp"
#include "GameCore/Unit/Commands/HeroTransformUnit.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d84630
HeroBaseHandler::~HeroBaseHandler() = default;

} // namespace GameCore::Unit::Commands
