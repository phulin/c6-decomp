#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAdjacentToOwnerAtWar.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentToOwnerAtWar>> autoregPlotAdjacentToOwnerAtWar;
}
