
#if 0 // XP2 scaffold
// GameCore::Analysis::Economy
// XP2 pending 0x21e1420
GameCore::Analysis::Economy::Economy() {
    /* XP2 assembly
    0x21e1420: ret
    */
    throw "TODO: reconstruct 0x21e1420";
}
// XP2 pending 0x21e1430
GameCore::FixedPoint GameCore::Analysis::Economy::CalculateBuildingValue(GameCore::BuildingTypes building) const {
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
    throw "TODO: reconstruct 0x21e1430";
}
// XP2 pending 0x21e1580
GameCore::FixedPoint GameCore::Analysis::Economy::CalculateYieldValue(GameCore::YieldTypes yieldType, GameCore::FixedPoint amount) const {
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
    throw "TODO: reconstruct 0x21e1580";
}
// XP2 pending 0x21e15e0
GameCore::FixedPoint GameCore::Analysis::Economy::CalculatePlayerYieldGrossRate(const GameCore::Player::Instance * player, GameCore::YieldTypes yieldType) const {
    /* XP2 assembly
    0x21e15e0: push   rbp
    0x21e15e1: push   r15
    0x21e15e3: push   r14
    0x21e15e5: push   r13
    0x21e15e7: push   r12
    0x21e15e9: push   rbx
    0x21e15ea: sub    rsp,0x28
    0x21e15ee: mov    r15d,ecx
    0x21e15f1: mov    rbx,rdx
    0x21e15f4: mov    r14,rdi
    0x21e15f7: test   rbx,rbx
    0x21e15fa: je     21e1645
    0x21e15fc: lea    rdi,[rsp+0x8]
    0x21e1601: xor    esi,esi
    0x21e1603: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21e1608: mov    rax,QWORD PTR [rip+0x19351a1]        # 3b167b0 <GameCore::YIELD_FOOD-0xf1148>
    0x21e160f: cmp    DWORD PTR [rax],r15d
    0x21e1612: je     21e1654
    0x21e1614: mov    rax,QWORD PTR [rip+0x192b23d]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x21e161b: cmp    DWORD PTR [rax],r15d
    0x21e161e: je     21e1654
    0x21e1620: lea    rbp,[rsp+0x10]
    0x21e1625: mov    rdi,rbp
    0x21e1628: mov    rsi,rbx
    0x21e162b: mov    edx,r15d
    0x21e162e: call   1f16aa0 <GameCore::Player::Instance::GetYieldRate(GameCore::YieldTypes) const@plt>
    0x21e1633: lea    rdi,[rsp+0x8]
    0x21e1638: mov    rsi,rbp
    0x21e163b: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21e1640: jmp    21e16d8
    0x21e1645: xor    esi,esi
    0x21e1647: mov    rdi,r14
    0x21e164a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21e164f: jmp    21e16e5
    0x21e1654: mov    rdi,rbx
    0x21e1657: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21e165c: mov    rbx,rax
    0x21e165f: mov    rdi,rbx
    0x21e1662: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x21e1667: mov    QWORD PTR [rsp+0x10],rax
    0x21e166c: mov    rdi,rbx
    0x21e166f: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x21e1674: mov    QWORD PTR [rsp+0x18],rax
    0x21e1679: lea    rdi,[rsp+0x10]
    0x21e167e: lea    rsi,[rsp+0x18]
    0x21e1683: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21e1688: test   al,al
    0x21e168a: je     21e16d8
    0x21e168c: lea    rbx,[rsp+0x10]
    0x21e1691: lea    rbp,[rsp+0x20]
    0x21e1696: lea    r12,[rsp+0x8]
    0x21e169b: lea    r13,[rsp+0x18]
    0x21e16a0: mov    rdi,rbx
    0x21e16a3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21e16a8: mov    rdi,rbp
    0x21e16ab: mov    rsi,rax
    0x21e16ae: mov    edx,r15d
    0x21e16b1: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x21e16b6: mov    rdi,r12
    0x21e16b9: mov    rsi,rbp
    0x21e16bc: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21e16c1: mov    rdi,rbx
    0x21e16c4: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21e16c9: mov    rdi,rbx
    0x21e16cc: mov    rsi,r13
    0x21e16cf: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21e16d4: test   al,al
    0x21e16d6: jne    21e16a0
    0x21e16d8: lea    rsi,[rsp+0x8]
    0x21e16dd: mov    rdi,r14
    0x21e16e0: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21e16e5: mov    rax,r14
    0x21e16e8: add    rsp,0x28
    0x21e16ec: pop    rbx
    0x21e16ed: pop    r12
    0x21e16ef: pop    r13
    0x21e16f1: pop    r14
    0x21e16f3: pop    r15
    0x21e16f5: pop    rbp
    0x21e16f6: ret
    */
    throw "TODO: reconstruct 0x21e15e0";
}
// XP2 pending 0x21e1700
GameCore::FixedPoint GameCore::Analysis::Economy::CalculatePlayerYieldNetRate(const GameCore::Player::Instance * player, GameCore::YieldTypes yieldType) const {
    /* XP2 assembly
    0x21e1700: push   rbp
    0x21e1701: push   r15
    0x21e1703: push   r14
    0x21e1705: push   r13
    0x21e1707: push   r12
    0x21e1709: push   rbx
    0x21e170a: sub    rsp,0x28
    0x21e170e: mov    ebp,ecx
    0x21e1710: mov    rbx,rdx
    0x21e1713: mov    r14,rdi
    0x21e1716: test   rbx,rbx
    0x21e1719: je     21e17e8
    0x21e171f: mov    rdi,rsp
    0x21e1722: mov    rdx,rbx
    0x21e1725: mov    ecx,ebp
    0x21e1727: call   1f95220 <GameCore::Analysis::Economy::CalculatePlayerYieldGrossRate(GameCore::Player::Instance const*, GameCore::YieldTypes) const@plt>
    0x21e172c: mov    rax,QWORD PTR [rip+0x193507d]        # 3b167b0 <GameCore::YIELD_FOOD-0xf1148>
    0x21e1733: cmp    DWORD PTR [rax],ebp
    0x21e1735: jne    21e17f4
    0x21e173b: mov    QWORD PTR [rsp+0x18],r14
    0x21e1740: mov    rdi,rbx
    0x21e1743: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21e1748: mov    rbx,rax
    0x21e174b: mov    rdi,rbx
    0x21e174e: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x21e1753: mov    QWORD PTR [rsp+0x8],rax
    0x21e1758: mov    rdi,rbx
    0x21e175b: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x21e1760: mov    QWORD PTR [rsp+0x10],rax
    0x21e1765: lea    rdi,[rsp+0x8]
    0x21e176a: lea    rsi,[rsp+0x10]
    0x21e176f: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21e1774: test   al,al
    0x21e1776: je     21e17e1
    0x21e1778: lea    rbx,[rsp+0x8]
    0x21e177d: lea    r15,[rsp+0x20]
    0x21e1782: mov    r12,rsp
    0x21e1785: lea    r13,[rsp+0x10]
    0x21e178a: nop    WORD PTR [rax+rax*1+0x0]
    0x21e1790: mov    rdi,rbx
    0x21e1793: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21e1798: mov    rbp,rax
    0x21e179b: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x21e17a0: mov    r14,rax
    0x21e17a3: mov    rdi,rbp
    0x21e17a6: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x21e17ab: mov    rdi,r14
    0x21e17ae: mov    esi,eax
    0x21e17b0: call   1f4db30 <GameCore::Rules::Economic::Instance::GetFoodConsumption(int)@plt>
    0x21e17b5: mov    rdi,r15
    0x21e17b8: mov    esi,eax
    0x21e17ba: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21e17bf: mov    rdi,r12
    0x21e17c2: mov    rsi,r15
    0x21e17c5: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21e17ca: mov    rdi,rbx
    0x21e17cd: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21e17d2: mov    rdi,rbx
    0x21e17d5: mov    rsi,r13
    0x21e17d8: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21e17dd: test   al,al
    0x21e17df: jne    21e1790
    0x21e17e1: mov    r14,QWORD PTR [rsp+0x18]
    0x21e17e6: jmp    21e1822
    0x21e17e8: xor    esi,esi
    0x21e17ea: mov    rdi,r14
    0x21e17ed: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21e17f2: jmp    21e182d
    0x21e17f4: mov    rax,QWORD PTR [rip+0x192b205]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x21e17fb: cmp    DWORD PTR [rax],ebp
    0x21e17fd: jne    21e1822
    0x21e17ff: mov    rdi,rbx
    0x21e1802: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x21e1807: lea    rbx,[rsp+0x8]
    0x21e180c: mov    rdi,rbx
    0x21e180f: mov    rsi,rax
    0x21e1812: call   1fb8cf8 <GameCore::Player::Treasury::GetTotalMaintenance() const@plt>
    0x21e1817: mov    rdi,rsp
    0x21e181a: mov    rsi,rbx
    0x21e181d: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21e1822: mov    rsi,rsp
    0x21e1825: mov    rdi,r14
    0x21e1828: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21e182d: mov    rax,r14
    0x21e1830: add    rsp,0x28
    0x21e1834: pop    rbx
    0x21e1835: pop    r12
    0x21e1837: pop    r13
    0x21e1839: pop    r14
    0x21e183b: pop    r15
    0x21e183d: pop    rbp
    0x21e183e: ret
    */
    throw "TODO: reconstruct 0x21e1700";
}
// XP2 pending 0x21e1840
int GameCore::Analysis::Economy::CountOutgoingTradeRoutes(const GameCore::Player::Instance * player) const {
    /* XP2 assembly
    0x21e1840: push   rax
    0x21e1841: test   rsi,rsi
    0x21e1844: je     21e1857
    0x21e1846: mov    rdi,rsi
    0x21e1849: call   1f6db60 <GameCore::Player::Instance::GetTrade() const@plt>
    0x21e184e: mov    rdi,rax
    0x21e1851: pop    rax
    0x21e1852: jmp    1fb8fe8 <GameCore::Player::Trade::CountOutgoingRoutes() const@plt>
    0x21e1857: xor    eax,eax
    0x21e1859: pop    rcx
    0x21e185a: ret
    */
    throw "TODO: reconstruct 0x21e1840";
}
// XP2 pending 0x21e1860
int GameCore::Analysis::Economy::GetOutgoingTradeRouteCapacity(const GameCore::Player::Instance * player) const {
    /* XP2 assembly
    0x21e1860: push   rax
    0x21e1861: test   rsi,rsi
    0x21e1864: je     21e1877
    0x21e1866: mov    rdi,rsi
    0x21e1869: call   1f6db60 <GameCore::Player::Instance::GetTrade() const@plt>
    0x21e186e: mov    rdi,rax
    0x21e1871: pop    rax
    0x21e1872: jmp    1fb9048 <GameCore::Player::Trade::GetOutgoingRouteCapacity() const@plt>
    0x21e1877: xor    eax,eax
    0x21e1879: pop    rcx
    0x21e187a: ret
    */
    throw "TODO: reconstruct 0x21e1860";
}
// XP2 pending 0x21e1880
int GameCore::Analysis::Economy::CountEnvoysActive(const GameCore::Player::Instance * player) const {
    /* XP2 assembly
    0x21e1880: push   rax
    0x21e1881: test   rsi,rsi
    0x21e1884: je     21e1897
    0x21e1886: mov    rdi,rsi
    0x21e1889: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x21e188e: mov    rdi,rax
    0x21e1891: pop    rax
    0x21e1892: jmp    1ebe5d0 <GameCore::Player::Influence::CountTokensGivenToAnyPlayer() const@plt>
    0x21e1897: xor    eax,eax
    0x21e1899: pop    rcx
    0x21e189a: ret
    */
    throw "TODO: reconstruct 0x21e1880";
}
#endif // XP2 scaffold
