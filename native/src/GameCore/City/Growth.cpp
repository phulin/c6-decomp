#include "FAutoVariable.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/City/Growth.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/FeatureAppealModifier.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/PlotCoord.hpp"

// Linux XP2 RVA 0x288a2a0
void GameCore::City::Growth::DoFoundCity() {
}

namespace GameCore::City {

// Linux XP2 RVA 0x288a250
Growth::~Growth() = default;

} // namespace GameCore::City
