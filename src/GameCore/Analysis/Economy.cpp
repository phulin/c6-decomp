#include "GameCore/Analysis/Economy.hpp"

#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Quests/Upkeep.hpp"

namespace GameCore::Analysis {

// Linux XP2 RVA 0x21e1420
Economy::Economy() = default;

// XP2 pending 0x21e1430
GameCore::FixedPoint Economy::CalculateBuildingValue(GameCore::BuildingTypes building) const {
    /* XP2 assembly
    0x21e1430: push   rbp
    0x21e1431: push   r15
    0x21e1433: push   r14
    0x21e1435: push   r13
    0x21e1437: push   r12
    0x21e1439: push   rbx
    0x21e143a: sub    rsp,0x38
    0x21e143e: mov    ebx,edx
    0x21e1440: mov    rbp,rdi
    0x21e1443: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x21e1448: mov    rdi,rax
    0x21e144b: mov    esi,ebx
    0x21e144d: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x21e1452: mov    rbx,rax
    0x21e1455: test   rbx,rbx
    0x21e1458: je     21e1557
    0x21e145e: mov    QWORD PTR [rsp+0x20],rbp
    0x21e1463: lea    rdi,[rsp+0x8]
    0x21e1468: xor    esi,esi
    0x21e146a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21e146f: mov    QWORD PTR [rsp+0x18],rbx
    0x21e1474: mov    rdi,rbx
    0x21e1477: call   1e83100 <GameCore::Definition::Building::GetYieldChanges() const@plt>
    0x21e147c: mov    rbp,rax
    0x21e147f: mov    rdi,rbp
    0x21e1482: call   1f35f60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange>::begin() const@plt>
    0x21e1487: mov    rbx,rax
    0x21e148a: mov    rdi,rbp
    0x21e148d: call   1f0b770 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange>::end() const@plt>
    0x21e1492: mov    r12,rax
    0x21e1495: cmp    rbx,r12
    0x21e1498: je     21e1501
    0x21e149a: lea    r13,[rsp+0x30]
    0x21e149f: lea    rbp,[rsp+0x10]
    0x21e14a4: lea    r14,[rsp+0x8]
    0x21e14a9: nop    DWORD PTR [rax+0x0]
    0x21e14b0: mov    rdi,QWORD PTR [rbx]
    0x21e14b3: test   rdi,rdi
    0x21e14b6: je     21e14f8
    0x21e14b8: call   1f9e8d0 <GameCore::Definition::Building_YieldChange::GetYieldReference() const@plt>
    0x21e14bd: test   rax,rax
    0x21e14c0: je     21e14f8
    0x21e14c2: mov    rdi,rax
    0x21e14c5: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x21e14ca: mov    r15d,eax
    0x21e14cd: mov    rdi,QWORD PTR [rbx]
    0x21e14d0: call   1fa3ba0 <GameCore::Definition::Building_YieldChange::GetYieldChange() const@plt>
    0x21e14d5: mov    rdi,r13
    0x21e14d8: mov    esi,eax
    0x21e14da: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21e14df: mov    rdi,rbp
    0x21e14e2: mov    edx,r15d
    0x21e14e5: mov    rcx,r13
    0x21e14e8: call   1f6ee70 <GameCore::Analysis::Economy::CalculateYieldValue(GameCore::YieldTypes, FixedPointT<8u>) const@plt>
    0x21e14ed: mov    rdi,r14
    0x21e14f0: mov    rsi,rbp
    0x21e14f3: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21e14f8: add    rbx,0x8
    0x21e14fc: cmp    r12,rbx
    0x21e14ff: jne    21e14b0
    0x21e1501: mov    rax,QWORD PTR [rip+0x192b4f8]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x21e1508: mov    ebx,DWORD PTR [rax]
    0x21e150a: mov    rdi,QWORD PTR [rsp+0x18]
    0x21e150f: call   1f816f0 <GameCore::Definition::Building::GetMaintenance() const@plt>
    0x21e1514: lea    rbp,[rsp+0x28]
    0x21e1519: mov    rdi,rbp
    0x21e151c: mov    esi,eax
    0x21e151e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21e1523: lea    r14,[rsp+0x10]
    0x21e1528: mov    rdi,r14
    0x21e152b: mov    edx,ebx
    0x21e152d: mov    rcx,rbp
    0x21e1530: call   1f6ee70 <GameCore::Analysis::Economy::CalculateYieldValue(GameCore::YieldTypes, FixedPointT<8u>) const@plt>
    0x21e1535: lea    rbx,[rsp+0x8]
    0x21e153a: mov    rdi,rbx
    0x21e153d: mov    rsi,r14
    0x21e1540: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21e1545: mov    rbp,QWORD PTR [rsp+0x20]
    0x21e154a: mov    rdi,rbp
    0x21e154d: mov    rsi,rbx
    0x21e1550: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21e1555: jmp    21e1561
    0x21e1557: xor    esi,esi
    0x21e1559: mov    rdi,rbp
    0x21e155c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21e1561: mov    rax,rbp
    0x21e1564: add    rsp,0x38
    0x21e1568: pop    rbx
    0x21e1569: pop    r12
    0x21e156b: pop    r13
    0x21e156d: pop    r14
    0x21e156f: pop    r15
    0x21e1571: pop    rbp
    0x21e1572: ret
    */
    xp2::unimplemented(0x21e1430);
}

// XP2 pending 0x21e1580
GameCore::FixedPoint Economy::CalculateYieldValue(GameCore::YieldTypes yieldType, GameCore::FixedPoint amount) const {
    /* XP2 assembly
    0x21e1580: push   r15
    0x21e1582: push   r14
    0x21e1584: push   rbx
    0x21e1585: sub    rsp,0x10
    0x21e1589: mov    r14,rcx
    0x21e158c: mov    rbx,rdi
    0x21e158f: mov    rax,QWORD PTR [rip+0x192b46a]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x21e1596: cmp    DWORD PTR [rax],edx
    0x21e1598: jne    21e15bf
    0x21e159a: lea    r15,[rsp+0x8]
    0x21e159f: movss  xmm0,DWORD PTR [rip+0xc1adad]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21e15a7: mov    rdi,r15
    0x21e15aa: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21e15af: mov    rdi,rbx
    0x21e15b2: mov    rsi,r14
    0x21e15b5: mov    rdx,r15
    0x21e15b8: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21e15bd: jmp    21e15ca
    0x21e15bf: mov    rdi,rbx
    0x21e15c2: mov    rsi,r14
    0x21e15c5: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21e15ca: mov    rax,rbx
    0x21e15cd: add    rsp,0x10
    0x21e15d1: pop    rbx
    0x21e15d2: pop    r14
    0x21e15d4: pop    r15
    0x21e15d6: ret
    */
    xp2::unimplemented(0x21e1580);
}

namespace {
const AI::ValueManager* yieldRules(const Player::Instance* player) {
    if (!player || !player->game) return nullptr;
    auto& game = *player->game;
    const auto* builder = game.map_instance ? &game.map_instance->build : game.GetSignals().build;
    return builder ? &builder->yields.defs : nullptr;
}
}

// Linux XP2 RVA 0x21e15e0
FixedPoint Economy::CalculatePlayerYieldGrossRate(const Player::Instance* player, YieldTypes yieldType) const {
    const auto* rules = yieldRules(player);
    if (!rules) return 0;
    const int index = int(yieldType);
    if (index != rules->types.food && index != rules->types.production)
        return FixedPoint::FromRaw(player->GetYieldRate(unsigned(index), *rules));
    FixedPoint total;
    if (const auto* cities = player->GetCities())
        for (const auto& [id, city] : cities->GetList())
            if (city.yields) total += FixedPoint::FromRaw(city.yields->GetYield(index));
    return total;
}

// Linux XP2 RVA 0x21e1700
FixedPoint Economy::CalculatePlayerYieldNetRate(const Player::Instance* player, YieldTypes yieldType) const {
    const auto* rules = yieldRules(player);
    if (!rules) return 0;
    auto total = CalculatePlayerYieldGrossRate(player, yieldType);
    if (int(yieldType) == rules->types.food) {
        const auto* cities = player->GetCities();
        if (cities && player->game->grants) {
            const auto& economic = player->game->grants->economic;
            for (const auto& [id, city] : cities->GetList())
                total -= FixedPoint{economic.GetFoodConsumption(city.city.GetPopulation())};
        }
    } else if (int(yieldType) == rules->types.gold) {
        total -= FixedPoint::FromRaw(player->GetTreasury()->GetTotalMaintenance(player->active_upkeep()->gold));
    }
    return total;
}

// Linux XP2 RVA 0x21e1840
int Economy::CountOutgoingTradeRoutes(const Player::Instance* player) const {
    const auto* trade = player ? player->GetTrade() : nullptr;
    return trade ? trade->CountOutgoingRoutes(&player->active_upkeep()->trade->manager) : 0;
}

// Linux XP2 RVA 0x21e1860
int Economy::GetOutgoingTradeRouteCapacity(const Player::Instance* player) const {
    const auto* trade = player ? player->GetTrade() : nullptr;
    return trade ? trade->GetOutgoingRouteCapacity() : 0;
}

// Linux XP2 RVA 0x21e1880
int Economy::CountEnvoysActive(const Player::Instance* player) const {
    const auto* orders = player && player->game ? player->game->GetSignals().envoys : nullptr;
    return orders ? orders->CountTokensGivenToAnyPlayer(player->GetID()) : 0;
}

} // namespace GameCore::Analysis
