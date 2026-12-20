#include "GameCore/Game/Climate/StormModel.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/RandomEvent_PillagedImprovement.hpp"
#include "GameCore/DroughtID.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/Storm.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/OneOffID.hpp"
#include "GameCore/StormID.hpp"

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2974f10
bool StormModel::HaveActiveStorm() const {
    return ClimateData::HaveActiveStorm();
}

// Linux XP2 RVA 0x2a135e0
GameCore::StormID StormModel::GetFirstActiveStorm() const {
    return ClimateData::GetFirstActiveStorm();
}

// Linux XP2 RVA 0x2c87cf0
GameCore::StormID StormModel::GetNextActiveStorm(const GameCore::StormID kID) const {
    return ClimateData::GetNextActiveStorm(kID);
}

} // namespace GameCore::Game::Climate
