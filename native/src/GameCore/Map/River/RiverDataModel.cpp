#include "GameCore/Map/River/RiverDataModel.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/River/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "Localization/String.hpp"

namespace GameCore::Map::River {

// Linux XP2 RVA 0x2de4d20
// Linux XP2 RVA 0x2de4dd0
RiverDataModel::~RiverDataModel() {
    ClearRivers();
}

} // namespace GameCore::Map::River
