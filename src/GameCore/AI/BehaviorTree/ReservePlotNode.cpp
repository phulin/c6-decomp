#include "GameCore/AI/BehaviorTree/ReservePlotNode.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Utilities.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26dfd20
ACTION_STATE ReservePlotNode::Update(NodeData& data, ACTION_STATE, bool, const Player::Instance& owner,
                                     BehaviorTree& currentTree) {
    using enum ACTION_STATE;
    const auto& config = owner.game->GetConfiguration(owner.GetID());
    if (config.IsHuman()) return BT_SUCCESS;
    auto& state = data.get<ReservePlotData>();
    const auto* name = state.ReservationTag.Get();
    const unsigned tag = name ? Utilities::MakeHash(name->c_str()) : 0;
    const auto* bid = state.ReservationValue.Get();
    const int value = bid ? *bid : 0;
    auto findCity = [&](IDType id) { return Simulation::TeleportOperations::FindCity(*owner.GetCities(), id); };

    // XP2 releases the old hold before checking the new point. Neither
    // field is cleared when the point is absent or invalid.
    if (state.CityId != UINT32_MAX && state.CityId != 0 && state.ReservedLoc >= 0) {
        const auto* city = findCity(state.CityId);
        if (!city) return BT_FAILURE;
        city->m_pCityBuildAI->ReleaseReservation(state.ReservedLoc, currentTree.GetControlId());
    }
    const auto* point = state.PlotToCheck.Get();
    if (!point || !point->IsValid()) return BT_SUCCESS;
    const auto* map = Context::Globals::GetMap();
    const auto* plot = map ? map->grid.GetPlot(*point) : nullptr;
    if (!plot) return BT_FAILURE;
    const auto owningCity = Simulation::TeleportOperations::GetOwningCity(
        map->GetImprovementYields().plots.at(plot->index));
    const auto* requested = state.ActualCity.Get();
    if (requested && findCity(*requested)) {
        state.CityId = *requested;
    } else {
        IdList cities;
        owner.GetAiControlManager().GetMyCities(currentTree.GetControlId(), cities);
        if (!cities.empty()) state.CityId = cities.front();
        else {
            if (owningCity.GetID() == UINT32_MAX) return BT_FAILURE;
            state.CityId = owningCity.GetID();
        }
    }
    if (int(owningCity.GetOwner()) != owner.GetID()) return BT_ERROR;
    if (config.IsHuman()) return BT_FAILURE;
    const auto* city = findCity(state.CityId);
    if (!city) return BT_FAILURE;
    state.ReservedLoc = city->m_pCityBuildAI->TryReservePlot(plot->GetLocation(), currentTree.GetControlId(),
                                                           FixedPoint{value}, tag);
    return state.ReservedLoc < 0 ? BT_FAILURE : BT_SUCCESS;
}

// XP2 pending 0x26e0020
const char * ReservePlotNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26e0020: push   rbp
    0x26e0021: push   r15
    0x26e0023: push   r14
    0x26e0025: push   rbx
    0x26e0026: push   rax
    0x26e0027: mov    rbx,rcx
    0x26e002a: mov    r15d,esi
    0x26e002d: mov    rbp,rdi
    0x26e0030: lea    rsi,[rip+0x71cd1b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26e0037: mov    rdi,rbx
    0x26e003a: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26e003f: mov    rdi,rbp
    0x26e0042: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26e0047: test   rax,rax
    0x26e004a: je     26e0071
    0x26e004c: mov    rdi,rbp
    0x26e004f: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26e0054: mov    r14d,DWORD PTR [rax]
    0x26e0057: mov    rdi,rbp
    0x26e005a: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26e005f: mov    ecx,DWORD PTR [rax+0x4]
    0x26e0062: cmp    r15d,0x3
    0x26e0066: jne    26e0082
    0x26e0068: lea    rsi,[rip+0x8252db]        # 2f0534a <typeinfo name for GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0+0x11a>
    0x26e006f: jmp    26e0089
    0x26e0071: lea    rsi,[rip+0x8252a3]        # 2f0531b <typeinfo name for GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0+0xeb>
    0x26e0078: mov    rdi,rbx
    0x26e007b: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26e0080: jmp    26e0096
    0x26e0082: lea    rsi,[rip+0x8252ac]        # 2f05335 <typeinfo name for GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0+0x105>
    0x26e0089: xor    eax,eax
    0x26e008b: mov    rdi,rbx
    0x26e008e: mov    edx,r14d
    0x26e0091: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26e0096: mov    rdi,rbx
    0x26e0099: add    rsp,0x8
    0x26e009d: pop    rbx
    0x26e009e: pop    r14
    0x26e00a0: pop    r15
    0x26e00a2: pop    rbp
    0x26e00a3: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26e0020);
}

// Linux XP2 RVA 0x26e00b0
void ReservePlotNode::Execute(NodeData&, BehaviorTree&, Manager&, Player::Instance&) {
}

} // namespace GameCore::AI::BehaviorTree
