#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Formation/MovementCost/Values.hpp"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Rules/Placement/ExpelOptions.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2becf00
void GameCore::Rules::Movement::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Movement {

// Linux XP2 RVA 0x2bece70
bool Instance::IsKindOf(uint type) const {
    return type == 0 || type == 0xcd11f644;
}

// Linux XP2 RVA 0x2bece90
bool Instance::IsFinalKindOf(uint type) const {
    return type == 0xcd11f644;
}

// Linux XP2 RVA 0x2bef000
uint Instance::GetID() const { return 0xcd11f644; }

} // namespace GameCore::Rules::Movement

namespace GameCore::Rules::Movement {

// Linux XP2 RVA 0x2becea0
Instance::Instance() = default;

} // namespace GameCore::Rules::Movement

// Linux XP2 RVA 0x2becee0
void GameCore::Rules::Movement::Instance::Write(::Serialization::OStream &) {}
