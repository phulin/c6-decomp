#include "GameCore/Rules/Placement/ExpelOptions.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Rules::Placement {

// Linux XP2 RVA 0x2882f20
ExpelOptions::ExpelOptions() { Clear(); }

} // namespace GameCore::Rules::Placement

namespace GameCore::Rules::Placement {

// Linux XP2 RVA 0x2bef010
void ExpelOptions::Clear() {
    eOnFailureAction = KEEP_ON_FAILURE;
    eMapLayer = Map::UnitLayers::INVALID_UNIT_LAYER;
    eReason = ExpelReason::NONE;
    ExpelFailedHandler = nullptr;
    ExpelTerrioryCheckHandler = nullptr;
    kExpeller.Reset();
    kExpellee.Reset();
}

// Linux XP2 RVA 0x2bf1080
void ExpelOptions::SetExpeller(Player::ComponentID id) { kExpeller = id; }

// Linux XP2 RVA 0x2bf1090
void ExpelOptions::SetFailureAction(FailureAction action) { eOnFailureAction = action; }

} // namespace GameCore::Rules::Placement
