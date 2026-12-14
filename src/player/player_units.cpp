
#if 0 // XP2 scaffold
// GameCore::Player::BasePromotion
// XP2 pending 0x2ba8790
AutoVariableString GameCore::Player::BasePromotion::toString() const {
    /* XP2 assembly
    0x2ba8790: push   r14
    0x2ba8792: push   rbx
    0x2ba8793: push   rax
    0x2ba8794: mov    rbx,rsi
    0x2ba8797: mov    r14,rdi
    0x2ba879a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ba879f: mov    esi,0x200
    0x2ba87a4: mov    rdi,r14
    0x2ba87a7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2ba87ac: mov    edx,DWORD PTR [rbx]
    0x2ba87ae: mov    ecx,DWORD PTR [rbx+0x4]
    0x2ba87b1: mov    r8d,DWORD PTR [rbx+0x8]
    0x2ba87b5: lea    rsi,[rip+0x3c1b69]        # 2f6a325 <RecycledIDContainerVersion_Current+0x711>
    0x2ba87bc: xor    eax,eax
    0x2ba87be: mov    rdi,r14
    0x2ba87c1: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ba87c6: mov    rax,r14
    0x2ba87c9: add    rsp,0x8
    0x2ba87cd: pop    rbx
    0x2ba87ce: pop    r14
    0x2ba87d0: ret
    0x2ba87d1: mov    rbx,rax
    0x2ba87d4: mov    rdi,r14
    0x2ba87d7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ba87dc: mov    rdi,rbx
    0x2ba87df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ba8790";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::ProposedPromotion
// XP2 pending 0x2ba8730
AutoVariableString GameCore::Player::ProposedPromotion::toString() const {
    /* XP2 assembly
    0x2ba8730: push   r14
    0x2ba8732: push   rbx
    0x2ba8733: push   rax
    0x2ba8734: mov    r14,rsi
    0x2ba8737: mov    rbx,rdi
    0x2ba873a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ba873f: mov    esi,0x200
    0x2ba8744: mov    rdi,rbx
    0x2ba8747: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2ba874c: mov    edx,DWORD PTR [r14]
    0x2ba874f: mov    ecx,DWORD PTR [r14+0x4]
    0x2ba8753: lea    rsi,[rip+0x3c1ba9]        # 2f6a303 <RecycledIDContainerVersion_Current+0x6ef>
    0x2ba875a: xor    eax,eax
    0x2ba875c: mov    rdi,rbx
    0x2ba875f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ba8764: mov    rax,rbx
    0x2ba8767: add    rsp,0x8
    0x2ba876b: pop    rbx
    0x2ba876c: pop    r14
    0x2ba876e: ret
    0x2ba876f: mov    r14,rax
    0x2ba8772: mov    rdi,rbx
    0x2ba8775: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ba877a: mov    rdi,r14
    0x2ba877d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ba8730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::RandomPromotionSelection
// XP2 pending 0x2ba86d0
AutoVariableString GameCore::Player::RandomPromotionSelection::toString() const {
    /* XP2 assembly
    0x2ba86d0: push   r14
    0x2ba86d2: push   rbx
    0x2ba86d3: push   rax
    0x2ba86d4: mov    r14,rsi
    0x2ba86d7: mov    rbx,rdi
    0x2ba86da: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ba86df: mov    esi,0x200
    0x2ba86e4: mov    rdi,rbx
    0x2ba86e7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2ba86ec: mov    edx,DWORD PTR [r14]
    0x2ba86ef: mov    ecx,DWORD PTR [r14+0x4]
    0x2ba86f3: lea    rsi,[rip+0x3c1be0]        # 2f6a2da <RecycledIDContainerVersion_Current+0x6c6>
    0x2ba86fa: xor    eax,eax
    0x2ba86fc: mov    rdi,rbx
    0x2ba86ff: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ba8704: mov    rax,rbx
    0x2ba8707: add    rsp,0x8
    0x2ba870b: pop    rbx
    0x2ba870c: pop    r14
    0x2ba870e: ret
    0x2ba870f: mov    r14,rax
    0x2ba8712: mov    rdi,rbx
    0x2ba8715: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ba871a: mov    rdi,r14
    0x2ba871d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ba86d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Units
// XP2 pending 0x2ba52c0
GameCore::Unit::Instance * GameCore::Player::Units::Create(const GameCore::Unit::InitializationParameters & kParameters, const GameCore::Unit::Placement::Parameters & kPlacement) {
    /* XP2 assembly
    0x2ba52c0: push   r15
    0x2ba52c2: push   r14
    0x2ba52c4: push   rbx
    0x2ba52c5: mov    r15,rdx
    0x2ba52c8: mov    r14,rdi
    0x2ba52cb: call   1e27100 <GameCore::Player::Units::Create(GameCore::Unit::InitializationParameters const&)@plt>
    0x2ba52d0: mov    rbx,rax
    0x2ba52d3: test   rbx,rbx
    0x2ba52d6: je     2ba52f9
    0x2ba52d8: mov    edx,0x1
    0x2ba52dd: xor    ecx,ecx
    0x2ba52df: mov    rdi,rbx
    0x2ba52e2: mov    rsi,r15
    0x2ba52e5: call   1e820d0 <GameCore::Unit::Placement::Set(GameCore::Unit::Instance*, GameCore::PlotCoord const&, unsigned int, unsigned int)@plt>
    0x2ba52ea: test   eax,eax
    0x2ba52ec: jne    2ba52fb
    0x2ba52ee: mov    rdi,r14
    0x2ba52f1: mov    rsi,rbx
    0x2ba52f4: call   1e41660 <GameCore::Player::Units::Destroy(GameCore::Unit::Instance*)@plt>
    0x2ba52f9: xor    ebx,ebx
    0x2ba52fb: mov    rax,rbx
    0x2ba52fe: pop    rbx
    0x2ba52ff: pop    r14
    0x2ba5301: pop    r15
    0x2ba5303: ret
    */
    throw "TODO: reconstruct 0x2ba52c0";
}
// XP2 pending 0x2ba5720
int GameCore::Player::Units::GetNumUnitsOfPromotionClass(const char * promotionClass) const {
    /* XP2 assembly
    0x2ba5720: push   rbp
    0x2ba5721: push   r15
    0x2ba5723: push   r14
    0x2ba5725: push   r13
    0x2ba5727: push   r12
    0x2ba5729: push   rbx
    0x2ba572a: sub    rsp,0x18
    0x2ba572e: mov    r14,rsi
    0x2ba5731: mov    r13,rdi
    0x2ba5734: add    r13,0xa0
    0x2ba573b: mov    rdi,r13
    0x2ba573e: call   1fad350 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::Begin() const@plt>
    0x2ba5743: mov    QWORD PTR [rsp+0x10],rax
    0x2ba5748: mov    rdi,r13
    0x2ba574b: call   1ee69d0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::End() const@plt>
    0x2ba5750: mov    QWORD PTR [rsp+0x8],rax
    0x2ba5755: lea    rdi,[rsp+0x10]
    0x2ba575a: lea    rsi,[rsp+0x8]
    0x2ba575f: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2ba5764: xor    r15d,r15d
    0x2ba5767: test   al,al
    0x2ba5769: je     2ba5817
    0x2ba576f: xor    r15d,r15d
    0x2ba5772: lea    rbp,[rsp+0x10]
    0x2ba5777: lea    r12,[rsp+0x8]
    0x2ba577c: jmp    2ba57b0
    0x2ba577e: mov    rdi,rbp
    0x2ba5781: call   1fa62c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x2ba5786: mov    rdi,rax
    0x2ba5789: call   1f7c000 <GameCore::Unit::Instance::GetMilitaryFormation() const@plt>
    0x2ba578e: cmp    eax,0x1
    0x2ba5791: je     2ba579e
    0x2ba5793: cmp    eax,0x2
    0x2ba5796: jne    2ba57a4
    0x2ba5798: add    r15d,0x3
    0x2ba579c: jmp    2ba57f3
    0x2ba579e: add    r15d,0x2
    0x2ba57a2: jmp    2ba57f3
    0x2ba57a4: add    r15d,0x1
    0x2ba57a8: jmp    2ba57f3
    0x2ba57aa: nop    WORD PTR [rax+rax*1+0x0]
    0x2ba57b0: mov    rdi,rbp
    0x2ba57b3: call   1fa62c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x2ba57b8: mov    rdi,rax
    0x2ba57bb: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x2ba57c0: mov    rdi,rax
    0x2ba57c3: call   1f61e90 <GameCore::Definition::Unit::GetPromotionClass() const@plt>
    0x2ba57c8: mov    rbx,rax
    0x2ba57cb: mov    rdi,rbp
    0x2ba57ce: call   1fa62c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x2ba57d3: mov    rdi,rax
    0x2ba57d6: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2ba57db: test   rbx,rbx
    0x2ba57de: je     2ba57f3
    0x2ba57e0: test   al,al
    0x2ba57e2: jne    2ba57f3
    0x2ba57e4: mov    rdi,rbx
    0x2ba57e7: mov    rsi,r14
    0x2ba57ea: call   1e838c0 <Platform::strcmp(char const*, char const*)@plt>
    0x2ba57ef: test   eax,eax
    0x2ba57f1: je     2ba577e
    0x2ba57f3: mov    rdi,rbp
    0x2ba57f6: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2ba57fb: mov    rdi,r13
    0x2ba57fe: call   1ee69d0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::End() const@plt>
    0x2ba5803: mov    QWORD PTR [rsp+0x8],rax
    0x2ba5808: mov    rdi,rbp
    0x2ba580b: mov    rsi,r12
    0x2ba580e: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2ba5813: test   al,al
    0x2ba5815: jne    2ba57b0
    0x2ba5817: mov    eax,r15d
    0x2ba581a: add    rsp,0x18
    0x2ba581e: pop    rbx
    0x2ba581f: pop    r12
    0x2ba5821: pop    r13
    0x2ba5823: pop    r14
    0x2ba5825: pop    r15
    0x2ba5827: pop    rbp
    0x2ba5828: ret
    */
    throw "TODO: reconstruct 0x2ba5720";
}
// XP2 pending 0x2421ea0
void GameCore::Player::Units::ChangeFreePass(GameCore::UnitTypes eBuildUnit) {
    /* XP2 assembly
    0x2421ea0: push   rbx
    0x2421ea1: sub    rsp,0x10
    0x2421ea5: mov    rbx,rdi
    0x2421ea8: mov    DWORD PTR [rsp+0xc],esi
    0x2421eac: lea    rdi,[rbx+0x280]
    0x2421eb3: call   1e025f0 <FAutoVariable<Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units>::edit()@plt>
    0x2421eb8: lea    rsi,[rsp+0xc]
    0x2421ebd: mov    rdi,rax
    0x2421ec0: call   1e49a70 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::UnitTypes const&)@plt>
    0x2421ec5: mov    rdi,rbx
    0x2421ec8: call   1fa78b0 <GameCore::Player::Units::SetCanEverTrain()@plt>
    0x2421ecd: add    rsp,0x10
    0x2421ed1: pop    rbx
    0x2421ed2: ret
    */
    throw "TODO: reconstruct 0x2421ea0";
}
// XP2 pending 0x2ba5890
void GameCore::Player::Units::RemoveFreePass(GameCore::UnitTypes eUnit) {
    /* XP2 assembly
    0x2ba5890: push   rbp
    0x2ba5891: push   r15
    0x2ba5893: push   r14
    0x2ba5895: push   r13
    0x2ba5897: push   r12
    0x2ba5899: push   rbx
    0x2ba589a: sub    rsp,0x28
    0x2ba589e: mov    r15d,esi
    0x2ba58a1: mov    r14,rdi
    0x2ba58a4: lea    rdi,[rsp+0x10]
    0x2ba58a9: call   1e66a70 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2ba58ae: lea    rbx,[r14+0x290]
    0x2ba58b5: mov    rdi,rbx
    0x2ba58b8: call   1e0b1a0 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2ba58bd: mov    rbp,rax
    0x2ba58c0: mov    rdi,rbx
    0x2ba58c3: call   1e7baf0 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2ba58c8: cmp    rbp,rax
    0x2ba58cb: je     2ba5908
    0x2ba58cd: lea    r12,[rsp+0x10]
    0x2ba58d2: lea    r13,[rsp+0xc]
    0x2ba58d7: nop    WORD PTR [rax+rax*1+0x0]
    0x2ba58e0: mov    eax,DWORD PTR [rbp+0x0]
    0x2ba58e3: mov    DWORD PTR [rsp+0xc],eax
    0x2ba58e7: cmp    eax,r15d
    0x2ba58ea: je     2ba58f7
    0x2ba58ec: mov    rdi,r12
    0x2ba58ef: mov    rsi,r13
    0x2ba58f2: call   1e49a70 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::UnitTypes const&)@plt>
    0x2ba58f7: add    rbp,0x4
    0x2ba58fb: mov    rdi,rbx
    0x2ba58fe: call   1e7baf0 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2ba5903: cmp    rbp,rax
    0x2ba5906: jne    2ba58e0
    0x2ba5908: lea    rdi,[r14+0x280]
    0x2ba590f: call   1e025f0 <FAutoVariable<Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units>::edit()@plt>
    0x2ba5914: lea    rsi,[rsp+0x10]
    0x2ba5919: mov    rdi,rax
    0x2ba591c: call   1e040c0 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2ba5921: mov    rdi,r14
    0x2ba5924: call   1fa78b0 <GameCore::Player::Units::SetCanEverTrain()@plt>
    0x2ba5929: lea    rdi,[rsp+0x10]
    0x2ba592e: call   1f66f10 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2ba5933: add    rsp,0x28
    0x2ba5937: pop    rbx
    0x2ba5938: pop    r12
    0x2ba593a: pop    r13
    0x2ba593c: pop    r14
    0x2ba593e: pop    r15
    0x2ba5940: pop    rbp
    0x2ba5941: ret
    0x2ba5942: jmp    2ba5944
    0x2ba5944: mov    rbx,rax
    0x2ba5947: lea    rdi,[rsp+0x10]
    0x2ba594c: call   1f66f10 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2ba5951: mov    rdi,rbx
    0x2ba5954: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ba5890";
}
// XP2 pending 0x2ba5fa0
void GameCore::Player::Units::SetBannedProductionYield(GameCore::YieldTypes eNewYield) {
    /* XP2 assembly
    0x2ba5fa0: push   rbp
    0x2ba5fa1: push   r15
    0x2ba5fa3: push   r14
    0x2ba5fa5: push   rbx
    0x2ba5fa6: sub    rsp,0x18
    0x2ba5faa: mov    rbx,rdi
    0x2ba5fad: mov    DWORD PTR [rsp+0xc],esi
    0x2ba5fb1: lea    rbp,[rbx+0x570]
    0x2ba5fb8: lea    rsi,[rsp+0xc]
    0x2ba5fbd: mov    rdi,rbp
    0x2ba5fc0: call   1e58af0 <void CopyAssignment<GameCore::YieldTypes, FAutoVariable<GameCore::YieldTypes, GameCore::Player::Units> >(FAutoVariable<GameCore::YieldTypes, GameCore::Player::Units>&, GameCore::YieldTypes const&)@plt>
    0x2ba5fc5: mov    DWORD PTR [rsp],0x1
    0x2ba5fcc: mov    rsi,rsp
    0x2ba5fcf: mov    rdi,rbp
    0x2ba5fd2: call   1ec7fc0 <FAutoVariable<GameCore::YieldTypes, GameCore::Player::Units>::operator==(GameCore::YieldTypes const&) const@plt>
    0x2ba5fd7: test   al,al
    0x2ba5fd9: je     2ba609c
    0x2ba5fdf: add    rbx,0x98
    0x2ba5fe6: mov    rdi,rbx
    0x2ba5fe9: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2ba5fee: mov    rdi,rax
    0x2ba5ff1: call   1f4d190 <GameCore::Player::Instance::EditCities()@plt>
    0x2ba5ff6: mov    rbx,rax
    0x2ba5ff9: mov    rdi,rbx
    0x2ba5ffc: call   1f11760 <GameCore::Player::Cities::begin()@plt>
    0x2ba6001: mov    QWORD PTR [rsp],rax
    0x2ba6005: mov    rdi,rbx
    0x2ba6008: call   1e8e6c0 <GameCore::Player::Cities::end()@plt>
    0x2ba600d: mov    QWORD PTR [rsp+0x10],rax
    0x2ba6012: mov    rdi,rsp
    0x2ba6015: lea    rsi,[rsp+0x10]
    0x2ba601a: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x2ba601f: test   al,al
    0x2ba6021: je     2ba609c
    0x2ba6023: mov    r15,rsp
    0x2ba6026: lea    r14,[rsp+0x10]
    0x2ba602b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2ba6030: mov    rdi,r15
    0x2ba6033: call   1eaff20 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2ba6038: mov    rbx,rax
    0x2ba603b: mov    rdi,rbx
    0x2ba603e: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x2ba6043: mov    rdi,rax
    0x2ba6046: call   1e12bc0 <GameCore::City::BuildQueue::GetCurrentProductionUnit() const@plt>
    0x2ba604b: mov    ebp,eax
    0x2ba604d: cmp    ebp,0xffffffff
    0x2ba6050: je     2ba6085
    0x2ba6052: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2ba6057: mov    rdi,rax
    0x2ba605a: mov    esi,ebp
    0x2ba605c: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2ba6061: mov    rdi,rax
    0x2ba6064: call   1e0e4e0 <GameCore::Definition::Unit::GetFormationClassHash() const@plt>
    0x2ba6069: mov    edi,eax
    0x2ba606b: call   1e356d0 <GameCore::Definition::Utility::NameToFormationClassType(int)@plt>
    0x2ba6070: cmp    eax,0x2
    0x2ba6073: je     2ba6085
    0x2ba6075: mov    rdi,rbx
    0x2ba6078: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x2ba607d: mov    rdi,rax
    0x2ba6080: call   1e44560 <GameCore::City::BuildQueue::PopFront()@plt>
    0x2ba6085: mov    rdi,r15
    0x2ba6088: call   1fa5a50 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x2ba608d: mov    rdi,r15
    0x2ba6090: mov    rsi,r14
    0x2ba6093: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x2ba6098: test   al,al
    0x2ba609a: jne    2ba6030
    0x2ba609c: add    rsp,0x18
    0x2ba60a0: pop    rbx
    0x2ba60a1: pop    r14
    0x2ba60a3: pop    r15
    0x2ba60a5: pop    rbp
    0x2ba60a6: ret
    */
    throw "TODO: reconstruct 0x2ba5fa0";
}
// XP2 pending 0x21d5f00
int GameCore::Player::Units::GetExtraBuildCharges(GameCore::UnitTypes eUnit) const {
    /* XP2 assembly
    0x21d5f00: push   rbp
    0x21d5f01: push   rbx
    0x21d5f02: push   rax
    0x21d5f03: mov    ebp,esi
    0x21d5f05: mov    rbx,rdi
    0x21d5f08: add    rbx,0x330
    0x21d5f0f: mov    rdi,rbx
    0x21d5f12: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21d5f17: mov    ecx,eax
    0x21d5f19: xor    eax,eax
    0x21d5f1b: test   ebp,ebp
    0x21d5f1d: js     21d5f30
    0x21d5f1f: cmp    ecx,ebp
    0x21d5f21: jle    21d5f30
    0x21d5f23: movsxd rsi,ebp
    0x21d5f26: mov    rdi,rbx
    0x21d5f29: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21d5f2e: mov    eax,DWORD PTR [rax]
    0x21d5f30: add    rsp,0x8
    0x21d5f34: pop    rbx
    0x21d5f35: pop    rbp
    0x21d5f36: ret
    */
    throw "TODO: reconstruct 0x21d5f00";
}
// XP2 pending 0x24282c0
void GameCore::Player::Units::ChangeUpgradeMilitaryFormationOnCityConquestCount(int iChange) {
    /* XP2 assembly
    0x24282c0: push   rax
    0x24282c1: add    esi,DWORD PTR [rdi+0x388]
    0x24282c7: add    rdi,0x378
    0x24282ce: mov    DWORD PTR [rsp+0x4],esi
    0x24282d2: lea    rsi,[rsp+0x4]
    0x24282d7: call   1f439e0 <FAutoVariable<int, GameCore::Player::Units>::operator=(int&&)@plt>
    0x24282dc: pop    rax
    0x24282dd: ret
    */
    throw "TODO: reconstruct 0x24282c0";
}
// XP2 pending 0x242ce60
void GameCore::Player::Units::ChangeEnableWallAttackWholeGame(int iNewValue) {
    /* XP2 assembly
    0x242ce60: push   rax
    0x242ce61: add    esi,DWORD PTR [rdi+0x550]
    0x242ce67: add    rdi,0x540
    0x242ce6e: mov    DWORD PTR [rsp+0x4],esi
    0x242ce72: lea    rsi,[rsp+0x4]
    0x242ce77: call   1f439e0 <FAutoVariable<int, GameCore::Player::Units>::operator=(int&&)@plt>
    0x242ce7c: pop    rax
    0x242ce7d: ret
    */
    throw "TODO: reconstruct 0x242ce60";
}
// XP2 pending 0x2036bb0
RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator GameCore::Player::Units::begin() const {
    /* XP2 assembly
    0x2036bb0: add    rdi,0xa0
    0x2036bb7: jmp    1f69a40 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::begin() const@plt>
    */
    throw "TODO: reconstruct 0x2036bb0";
}
// XP2 pending 0x2036bc0
RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator GameCore::Player::Units::end() const {
    /* XP2 assembly
    0x2036bc0: add    rdi,0xa0
    0x2036bc7: jmp    1f7ddd0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::end() const@plt>
    */
    throw "TODO: reconstruct 0x2036bc0";
}
// XP2 pending 0x1fe4da0
RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator GameCore::Player::Units::begin() {
    /* XP2 assembly
    0x1fe4da0: add    rdi,0xa0
    0x1fe4da7: jmp    1fb10a0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::begin()@plt>
    */
    throw "TODO: reconstruct 0x1fe4da0";
}
// XP2 pending 0x1fe4db0
RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator GameCore::Player::Units::end() {
    /* XP2 assembly
    0x1fe4db0: add    rdi,0xa0
    0x1fe4db7: jmp    1f21ee0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::end()@plt>
    */
    throw "TODO: reconstruct 0x1fe4db0";
}
// XP2 pending 0x2ba84f0
AutoVariableString GameCore::Player::Units::toString() const {
    /* XP2 assembly
    0x2ba84f0: push   r14
    0x2ba84f2: push   rbx
    0x2ba84f3: push   rax
    0x2ba84f4: mov    r14,rsi
    0x2ba84f7: mov    rbx,rdi
    0x2ba84fa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ba84ff: lea    rsi,[rip+0x3c1cc1]        # 2f6a1c7 <RecycledIDContainerVersion_Current+0x5b3>
    0x2ba8506: mov    rdi,rbx
    0x2ba8509: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba850e: lea    rsi,[r14+0x120]
    0x2ba8515: mov    rdi,rbx
    0x2ba8518: call   1e54420 <AutoVariableString& operator<< <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units> const&)@plt>
    0x2ba851d: lea    rsi,[rip+0x3c1cb3]        # 2f6a1d7 <RecycledIDContainerVersion_Current+0x5c3>
    0x2ba8524: mov    rdi,rbx
    0x2ba8527: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba852c: lea    rsi,[r14+0x190]
    0x2ba8533: mov    rdi,rbx
    0x2ba8536: call   1eb2c00 <AutoVariableString& operator<< <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units> const&)@plt>
    0x2ba853b: lea    rsi,[rip+0x3c1cab]        # 2f6a1ed <RecycledIDContainerVersion_Current+0x5d9>
    0x2ba8542: mov    rdi,rbx
    0x2ba8545: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba854a: lea    rsi,[r14+0x148]
    0x2ba8551: mov    rdi,rbx
    0x2ba8554: call   1e77700 <AutoVariableString& operator<< <bool, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<bool, GameCore::Player::Units> const&)@plt>
    0x2ba8559: lea    rsi,[rip+0x3c1ca2]        # 2f6a202 <RecycledIDContainerVersion_Current+0x5ee>
    0x2ba8560: mov    rdi,rbx
    0x2ba8563: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba8568: lea    rsi,[r14+0x160]
    0x2ba856f: mov    rdi,rbx
    0x2ba8572: call   1e77700 <AutoVariableString& operator<< <bool, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<bool, GameCore::Player::Units> const&)@plt>
    0x2ba8577: lea    rsi,[rip+0x3c1c96]        # 2f6a214 <RecycledIDContainerVersion_Current+0x600>
    0x2ba857e: mov    rdi,rbx
    0x2ba8581: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba8586: lea    rsi,[r14+0x178]
    0x2ba858d: mov    rdi,rbx
    0x2ba8590: call   1e77700 <AutoVariableString& operator<< <bool, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<bool, GameCore::Player::Units> const&)@plt>
    0x2ba8595: lea    rsi,[rip+0x3c1c8a]        # 2f6a226 <RecycledIDContainerVersion_Current+0x612>
    0x2ba859c: mov    rdi,rbx
    0x2ba859f: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba85a4: lea    rsi,[r14+0x1b8]
    0x2ba85ab: mov    rdi,rbx
    0x2ba85ae: call   1ef8580 <AutoVariableString& operator<< <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units> const&)@plt>
    0x2ba85b3: lea    rsi,[rip+0x378a2d]        # 2f20fe7 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xa77>
    0x2ba85ba: mov    rdi,rbx
    0x2ba85bd: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba85c2: lea    rsi,[r14+0x208]
    0x2ba85c9: mov    rdi,rbx
    0x2ba85cc: call   1f1ccc0 <AutoVariableString& operator<< <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units> const&)@plt>
    0x2ba85d1: lea    rsi,[rip+0x378a76]        # 2f2104e <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xade>
    0x2ba85d8: mov    rdi,rbx
    0x2ba85db: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba85e0: lea    rsi,[r14+0x230]
    0x2ba85e7: mov    rdi,rbx
    0x2ba85ea: call   1ef8580 <AutoVariableString& operator<< <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units> const&)@plt>
    0x2ba85ef: lea    rsi,[rip+0x3c1c44]        # 2f6a23a <RecycledIDContainerVersion_Current+0x626>
    0x2ba85f6: mov    rdi,rbx
    0x2ba85f9: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba85fe: lea    rsi,[r14+0x258]
    0x2ba8605: mov    rdi,rbx
    0x2ba8608: call   1ef8580 <AutoVariableString& operator<< <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units> const&)@plt>
    0x2ba860d: lea    rsi,[rip+0x3c1c53]        # 2f6a267 <RecycledIDContainerVersion_Current+0x653>
    0x2ba8614: mov    rdi,rbx
    0x2ba8617: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba861c: lea    rsi,[r14+0x280]
    0x2ba8623: mov    rdi,rbx
    0x2ba8626: call   1e54420 <AutoVariableString& operator<< <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units> const&)@plt>
    0x2ba862b: lea    rsi,[rip+0x3c1c46]        # 2f6a278 <RecycledIDContainerVersion_Current+0x664>
    0x2ba8632: mov    rdi,rbx
    0x2ba8635: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba863a: lea    rsi,[r14+0x2a8]
    0x2ba8641: mov    rdi,rbx
    0x2ba8644: call   1e54420 <AutoVariableString& operator<< <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units> const&)@plt>
    0x2ba8649: lea    rsi,[rip+0x3c1c40]        # 2f6a290 <RecycledIDContainerVersion_Current+0x67c>
    0x2ba8650: mov    rdi,rbx
    0x2ba8653: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba8658: lea    rsi,[r14+0x2d0]
    0x2ba865f: mov    rdi,rbx
    0x2ba8662: call   1e50020 <AutoVariableString& operator<< <eastl::hash_map<unsigned int, eastl::hash_map<unsigned int, unsigned int, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<eastl::hash_map<unsigned int, eastl::hash_map<unsigned int, unsigned int, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>, GameCore::Player::Units> const&)@plt>
    0x2ba8667: lea    rsi,[rip+0x3c1c3d]        # 2f6a2ab <RecycledIDContainerVersion_Current+0x697>
    0x2ba866e: mov    rdi,rbx
    0x2ba8671: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba8676: lea    rsi,[r14+0x320]
    0x2ba867d: mov    rdi,rbx
    0x2ba8680: call   1ef8580 <AutoVariableString& operator<< <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units> const&)@plt>
    0x2ba8685: lea    rsi,[rip+0x3c1c36]        # 2f6a2c2 <RecycledIDContainerVersion_Current+0x6ae>
    0x2ba868c: mov    rdi,rbx
    0x2ba868f: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba8694: add    r14,0x348
    0x2ba869b: mov    rdi,rbx
    0x2ba869e: mov    rsi,r14
    0x2ba86a1: call   1efa170 <AutoVariableString& operator<< <int, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<int, GameCore::Player::Units> const&)@plt>
    0x2ba86a6: mov    rax,rbx
    0x2ba86a9: add    rsp,0x8
    0x2ba86ad: pop    rbx
    0x2ba86ae: pop    r14
    0x2ba86b0: ret
    0x2ba86b1: mov    r14,rax
    0x2ba86b4: mov    rdi,rbx
    0x2ba86b7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ba86bc: mov    rdi,r14
    0x2ba86bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ba84f0";
}
#endif // XP2 scaffold
