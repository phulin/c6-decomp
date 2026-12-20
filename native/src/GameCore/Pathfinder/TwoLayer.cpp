#include "GameCore/Pathfinder/TwoLayer.hpp"
#include "FixedPointT.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Planning/PlotsOnly.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Pathfinder/InitializationParameters.hpp"
#include "GameCore/Pathfinder/WorkingNode.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "RecycledIDContainer.hpp"

namespace GameCore::Pathfinder {

// Linux XP2 RVA 0x2a53e50
TwoLayer::TwoLayer() = default;

} // namespace GameCore::Pathfinder
