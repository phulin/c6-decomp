#include "FAutoVariableAccess.inl"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/CampLocationEvaluation.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x263cf10
GameCore::Barbarian::Instance * Manager::GetTribe(int index) {
    return EditTribe(index);
}

} // namespace GameCore::Barbarian

// Linux XP2 RVA 0x21a36b0
const GameCore::Barbarian::ClansManager & GameCore::Barbarian::Manager::GetClansManager() const { return m_kClansManager.get(); }
