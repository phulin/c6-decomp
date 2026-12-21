#include "GameCore/Player/ComponentID.inl"
#include "GameEffects/ImprovementReference.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlayerHasImprovement.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x23ddeb0
ImprovementReference::ImprovementReference() = default;

// Linux XP2 RVA 0x242ea20
GameEffects::ImprovementReference ImprovementReference::Create(GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementInitializationParameters & kParams) {
    return ImprovementReference(plot, kParams.m_eType);
}

// Linux XP2 RVA 0x23de050
bool ImprovementReference::operator==(const GameEffects::ImprovementReference & other) const {
    return PlotIndex == other.PlotIndex && CityId == other.CityId &&
           eImprovement == other.eImprovement && ePlayerId == other.ePlayerId;
}

// Linux XP2 RVA 0x23de0a0
bool ImprovementReference::operator<(const GameEffects::ImprovementReference & other) const {
    return std::make_tuple(PlotIndex, eImprovement, CityId, ePlayerId) <
           std::make_tuple(other.PlotIndex, other.eImprovement, other.CityId, other.ePlayerId);
}

} // namespace GameEffects
