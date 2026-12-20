#include "GameCore/Unit/Espionage.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/SpyZombify.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "Localization/String.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c15fe0
Espionage::~Espionage() = default;

} // namespace GameCore::Unit
