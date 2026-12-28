#include "GameEffects/Requirements/PlotAdjacentToOwnerAtWar.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "FixedPointT.inl"
#include "au/GameEffects/Requirements/PlotAdjacentToOwnerAtWar.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c4f90
void PlotAdjacentToOwnerAtWar::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c52d0
// Linux XP2 RVA 0x23c5380
PlotAdjacentToOwnerAtWar::~PlotAdjacentToOwnerAtWar() {
    m_OnUnitMovedEventHandle.Unsubscribe();
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPeaceDeclaredHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c4f80
const char* PlotAdjacentToOwnerAtWar::GetTypeName() {
    return "REQUIREMENT_PLOT_ADJACENT_TO_OWNER_AT_WAR";
}

// Linux XP2 RVA 0x23c54e0
void PlotAdjacentToOwnerAtWar::OnUnitMoved(
    GameCore::Unit::Instance * pUnit,
    const GameCore::PlotCoord &,
    const GameCore::PlotCoord &) {
    const auto* context = GetContext()->TryQueryInterface<IUnitInterface>();
    if (context && context->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
    const auto* subject = GetSubject()->TryQueryInterface<IUnitInterface>();
    if (subject && subject->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23c53a0
RequirementState PlotAdjacentToOwnerAtWar::Test() {
    const auto& context = GetContext();
    auto* ownerPlayerIFace = context->QueryInterface<IPlayerInterface>();
    const auto& subject = GetSubject();
    auto* subjectPlayerIFace = subject->QueryInterface<IPlayerInterface>();

    if (ownerPlayerIFace && subjectPlayerIFace) {
        if (ownerPlayerIFace->GetPlayerId() == subjectPlayerIFace->GetPlayerId())
            return RequirementState::NeverMet;

        auto* ownerPlotIFace = context->QueryInterface<IPlotInterface>();
        auto* subjectPlotIFace = subject->QueryInterface<IPlotInterface>();
        if (ownerPlotIFace && subjectPlotIFace) {
            const auto* map = GameCore::Context::Globals::GetMap();
            int distance = map->GetPlotDistance(ownerPlotIFace->GetPlotLocation(),
                                                subjectPlotIFace->GetPlotLocation());
            if (distance >= m_MinDistance && distance <= m_MaxDistance) {
                if (ownerPlayerIFace->GetPlayer()->IsAtWarWith(subjectPlayerIFace->GetPlayerId()))
                    return RequirementState::Met;
                return RequirementState::NotMet;
            }
            if (ownerPlotIFace->IsFixedLocation() && subjectPlotIFace->IsFixedLocation())
                return RequirementState::NeverMet;
            return RequirementState::NotMet;
        }
    }
    return RequirementState::NeverMet;
}

// Linux XP2 RVA 0x23c4fa0
bool PlotAdjacentToOwnerAtWar::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_MinDistance = arguments.GetNumericValue("MinDistance", FixedPointT<8>(1)).AsInt();
    m_MaxDistance = arguments.GetNumericValue("MaxDistance", FixedPointT<8>(1)).AsInt();

    const auto& context = GetContext();
    const auto* contextPlayer = context->QueryInterface<IPlayerInterface>();
    const auto& subject = GetSubject();
    const auto* subjectPlayer = subject->QueryInterface<IPlayerInterface>();
    const auto* contextPlot = context->QueryInterface<IPlotInterface>();
    const auto* subjectPlot = subject->QueryInterface<IPlotInterface>();
    if (!contextPlayer || !subjectPlayer || !contextPlot || !subjectPlot) return false;

    const auto* contextUnit = context->TryQueryInterface<IUnitInterface>();
    const auto* subjectUnit = subject->TryQueryInterface<IUnitInterface>();
    if (contextUnit || subjectUnit) {
        {
        auto& signals_ = parameters.GameEffects.GetSignals();
        m_OnUnitMovedEventHandle = signals_.OnUnitMoved.Subscribe(
            // Linux XP2 RVA 0x24173f0
            [this](GameCore::Unit::Instance* unit, const GameCore::PlotCoord& from,
                   const GameCore::PlotCoord& to) {
                OnUnitMoved(unit, from, to);
            });
        }
    }
    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnWarDeclaredHandle = signals_.OnWarDeclared.Subscribe(
        // Linux XP2 RVA 0x24174d0
        [this](GameCore::Player::Instance* const& a,
               GameCore::Player::Instance* const& b,
               GameCore::WarTypes warType,
               bool) {
            OnWarDeclared(a, b, warType);
        });
    }
    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnPeaceDeclaredHandle = signals_.OnPeaceDeclared.Subscribe(
        // Linux XP2 RVA 0x24175b0
        [this](GameCore::Player::Instance* const& a,
               GameCore::Player::Instance* const& b) {
            OnPeaceDeclared(a, b);
        });
    }
    return true;
}

// Linux XP2 RVA 0x23c5590
void PlotAdjacentToOwnerAtWar::OnWarDeclared(
    const GameEffects::PlayerReference& a,
    const GameEffects::PlayerReference& b,
    GameCore::WarTypes) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    if (context) {
        const auto player = context->GetPlayerId();
        if (player == a->GetID() || player == b->GetID()) Invalidate();
    }
}

// Linux XP2 RVA 0x23c5600
void PlotAdjacentToOwnerAtWar::OnPeaceDeclared(
    const GameEffects::PlayerReference& a,
    const GameEffects::PlayerReference& b) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    if (context) {
        const auto player = context->GetPlayerId();
        if (player == a->GetID() || player == b->GetID()) Invalidate();
    }
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotAdjacentToOwnerAtWar.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentToOwnerAtWar>> autoregPlotAdjacentToOwnerAtWar;
}
