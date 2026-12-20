#include "GameCore/City/Instance.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Data/VariantMap.hpp"
#include "FAutoArchive.hpp"
#include "GameAttribute.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/IInitializationParameters.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Rules/Placement/ExpelOptions.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/FoundCity.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/Validation.hpp"
#include "TrackedValue.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x1fcd170
const GameCore::AI::CityBuild & Instance::GetCityBuildAI() const {
    return *m_pCityBuildAI;
}

// Linux XP2 RVA 0x21274c0
GameCore::AI::CityBuild & Instance::EditCityBuildAI() {
    return *m_pCityBuildAI;
}

// Linux XP2 RVA 0x2420510
GameCore::City::Trade & Instance::EditTrade() { return m_kTrade.edit(); }

// Linux XP2 RVA 0x2717930
bool Instance::HasCityBuildAI() const {
    return m_pCityBuildAI != nullptr;
}

} // namespace GameCore::City
