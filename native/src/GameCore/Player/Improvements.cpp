#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/BuildImprovement.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b1d570
const GameCore::Player::Instance & Improvements::GetPlayer() const { return *m_pPlayer; }

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2b1cf00
Improvements::~Improvements() = default;

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x27dcaf0
uint Improvements::GetImprovementPlotListSize() const {
    return m_aiImprovements.get().size();
}

// Linux XP2 RVA 0x2b1cff0
void Improvements::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
}

} // namespace GameCore::Player
