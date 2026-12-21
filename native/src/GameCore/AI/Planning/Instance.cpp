#include "GameCore/AI/Planning/Instance.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "RecycledIDContainer.hpp"

// Linux XP2 RVA 0x21a36f0
bool GameCore::AI::Planning::Instance::HasPotentialKill() const {
    return m_hasKill;
}

// Linux XP2 RVA 0x294a970
bool GameCore::AI::Planning::Instance::GetsCombatInfo() const {
    return true;
}

namespace GameCore::AI::Planning {

// Linux XP2 RVA 0x21b7a00
Instance::~Instance() {
    m_availablePlots.clear();
}

// Linux XP2 RVA 0x21b7c20
void Instance::Reinitialize(const GameCore::AI::Targets & targets, int) {
    // XP2 retains the original search horizon and allocation.
    m_availablePlots.clear();
    SetupTargets(targets);
}

// Linux XP2 RVA 0x21b8b00
const GameCore::AI::Planning::Instance::TargetInformation * Instance::TargetInfo(GameCore::Player::ComponentID id, GameCore::AI::AiTargetType targetType) const {
    // Linux XP2 RVA 0x21b9690
    const auto matches = [&id, targetType](const TargetInformation& target) {
        return target.TargetId == id && (targetType == AiTargetType{-1} || targetType == target.TargetType);
    };
    for (const auto& target : m_availableTargets)
        if (matches(target)) return &target;
    return nullptr;
}

// Linux XP2 RVA 0x21b9d80
const GameCore::Unit::Instance * Instance::GetUnit() const { return m_unit; }

// Linux XP2 RVA 0x21b9d90
size_t Instance::size() const { return m_availablePlots.size(); }

} // namespace GameCore::AI::Planning

// Linux XP2 RVA 0x21a39d0
const GameCore::AI::Planning::Instance::TargetPlanning & GameCore::AI::Planning::Instance::GetPotentialTargets() const { return m_availableTargets; }

namespace GameCore::AI::Planning {

// Linux XP2 RVA 0x21b88f0
bool Instance::IsUnit(GameCore::IDType id) const {
    return m_unit->GetID() == id;
}

} // namespace GameCore::AI::Planning
