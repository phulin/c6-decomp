#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Rules/Placement/ExpelOptions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Rules::Placement {

// Linux XP2 RVA 0x2bef0f0
bool Instance::IsKindOf(uint type) const { return !type || type == GetID(); }

// Linux XP2 RVA 0x2bef110
bool Instance::IsFinalKindOf(uint type) const { return type == GetID(); }

} // namespace GameCore::Rules::Placement
