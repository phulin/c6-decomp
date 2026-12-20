#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/UnitEfficiencyInfo.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"

// Linux XP2 RVA 0x21bee70
void GameCore::AI::UnitProduction::Reset() {
    this->m_hasTargets = false;
}

// Linux XP2 RVA 0x21c0030
void GameCore::AI::UnitProduction::Init(int numFlavors) {
}

namespace GameCore::AI {

// Linux XP2 RVA 0x21bde90
UnitProduction::UnitProduction() {
    m_player = nullptr;
    m_hasTargets = false;
}

// Linux XP2 RVA 0x21bdee0
void UnitProduction::Initialize(GameCore::Player::Instance * player) {
    m_player = player;
}

// Linux XP2 RVA 0x21bdef0
void UnitProduction::Uninitialize() {
    m_player = nullptr;
}

// Linux XP2 RVA 0x21bee80
bool UnitProduction::IsReady() const {
    return m_hasTargets && !m_offenseUnits.empty();
}

// Linux XP2 RVA 0x21bf4a0
bool UnitProduction::HasUnitAiType(GameCore::UnitTypes unit, GameCore::UnitAITypes aiType) {
    if (unit == UnitTypes{-1} || aiType == UnitAITypes{-1}) return false;
    if (!GlobalAi::IsInstanced() || !GlobalAi::Get().IsInitialized()) return false;
    return Context::Globals::GetGame()->GetGlobalAi().GetUnitEfficiencyManager().HasAiType(unit, aiType);
}

// Linux XP2 RVA 0x21bf7b0
bool UnitProduction::IsUnitOfConcern(GameCore::UnitTypes unit, bool ignoreObsoleteUnits) const {
    const auto* row = std::find_if(begin(), end(),
        // Linux XP2 RVA 0x21c0ea0
        [unit](const UnitEfficiencyInfo& entry) { return entry.UnitType == unit; });
    return row != end() && (!ignoreObsoleteUnits || !row->IsObsolete);
}

// Linux XP2 RVA 0x21bf840
bool UnitProduction::IsObsoleteUnitOfConcern(GameCore::UnitTypes unit) const {
    const auto* row = std::find_if(begin(), end(),
        // Linux XP2 RVA 0x21c0eb0
        [unit](const UnitEfficiencyInfo& entry) { return entry.UnitType == unit; });
    return row != end() && row->IsObsolete;
}

// Linux XP2 RVA 0x21bf970
GameCore::FixedPoint UnitProduction::GetUnitEfficiency(GameCore::UnitTypes unit) const {
    const auto* row = std::find_if(begin(), end(),
        // Linux XP2 RVA 0x21c0ed0
        [&unit](const UnitEfficiencyInfo& entry) { return entry.UnitType == unit; });
    return row != end() ? row->RawEfficiency : FixedPoint{0.0f};
}

// Linux XP2 RVA 0x21bfc80
GameCore::UnitAITypes UnitProduction::DefaultUnitAi(GameCore::UnitTypes unit) {
    if (!GlobalAi::IsInstanced() || !GlobalAi::Get().IsInitialized()) return UnitAITypes{-1};
    const auto& manager = Context::Globals::GetGame()->GetGlobalAi().GetUnitEfficiencyManager();
    for (int role = 3; role >= 0; --role)
        if (manager.HasAiType(unit, UnitAITypes(role))) return UnitAITypes(role);
    return UnitAITypes{-1};
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x21bdec0
UnitProduction::~UnitProduction() = default;

} // namespace GameCore::AI
