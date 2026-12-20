#include "GameCore/Game/Economic/Manager.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Economic/ResourceMonopolySummary.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Game::Economic {

// Linux XP2 RVA 0x26472b0
void Manager::DoTurn() { RecalculateValues(); }

// Linux XP2 RVA 0x26472c0
void Manager::RecalculateValues() {
    if (!IsActive()) return;
    CalculatePlayerControlledResources();
    CalculateResourceMonopolies();
}

} // namespace GameCore::Game::Economic
