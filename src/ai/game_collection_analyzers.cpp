
#if 0 // XP2 scaffold
// GameCore::AI::AllCapitalCitiesAnalyzer
// XP2 pending 0x20bb640
void GameCore::AI::AllCapitalCitiesAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bb640: mov    QWORD PTR [rsi+0x70],0x0
    0x20bb648: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bb64f: cmp    QWORD PTR [rsi+0x80],0x0
    0x20bb657: je     20bb663
    0x20bb659: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bb663: ret
    */
    throw "TODO: reconstruct 0x20bb640";
}
// XP2 pending 0x20bb670
bool GameCore::AI::AllCapitalCitiesAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bb670: push   r15
    0x20bb672: push   r14
    0x20bb674: push   r12
    0x20bb676: push   rbx
    0x20bb677: push   rax
    0x20bb678: mov    r12,rsi
    0x20bb67b: mov    rdi,QWORD PTR [r12+0x80]
    0x20bb683: test   rdi,rdi
    0x20bb686: je     20bb726
    0x20bb68c: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20bb691: mov    rdi,rax
    0x20bb694: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20bb699: mov    r14,rax
    0x20bb69c: mov    ebx,DWORD PTR [r12+0xd0]
    0x20bb6a4: mov    rdi,r14
    0x20bb6a7: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20bb6ac: mov    rdi,rax
    0x20bb6af: call   1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20bb6b4: cmp    ebx,eax
    0x20bb6b6: jge    20bb726
    0x20bb6b8: mov    r15,rsp
    0x20bb6bb: nop    DWORD PTR [rax+rax*1+0x0]
    0x20bb6c0: mov    rdi,r14
    0x20bb6c3: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20bb6c8: movsxd rsi,DWORD PTR [r12+0xd0]
    0x20bb6d0: lea    ecx,[rsi+0x1]
    0x20bb6d3: mov    DWORD PTR [r12+0xd0],ecx
    0x20bb6db: mov    rdi,rax
    0x20bb6de: call   1f725a0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x20bb6e3: mov    rdi,r15
    0x20bb6e6: mov    rsi,rax
    0x20bb6e9: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x20bb6ee: mov    rdi,r15
    0x20bb6f1: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x20bb6f6: mov    rbx,rax
    0x20bb6f9: test   rbx,rbx
    0x20bb6fc: je     20bb70a
    0x20bb6fe: mov    rdi,rbx
    0x20bb701: call   1ef4ec0 <GameCore::City::Instance::IsCapital() const@plt>
    0x20bb706: test   al,al
    0x20bb708: jne    20bb734
    0x20bb70a: mov    ebx,DWORD PTR [r12+0xd0]
    0x20bb712: mov    rdi,r14
    0x20bb715: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20bb71a: mov    rdi,rax
    0x20bb71d: call   1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20bb722: cmp    ebx,eax
    0x20bb724: jl     20bb6c0
    0x20bb726: xor    eax,eax
    0x20bb728: add    rsp,0x8
    0x20bb72c: pop    rbx
    0x20bb72d: pop    r12
    0x20bb72f: pop    r14
    0x20bb731: pop    r15
    0x20bb733: ret
    0x20bb734: mov    QWORD PTR [r12+0x70],rbx
    0x20bb739: mov    al,0x1
    0x20bb73b: jmp    20bb728
    */
    throw "TODO: reconstruct 0x20bb670";
}
// XP2 pending 0x20bb740
void GameCore::AI::AllCapitalCitiesAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bb740: mov    QWORD PTR [rsi+0x70],0x0
    0x20bb748: ret
    */
    throw "TODO: reconstruct 0x20bb740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AllCapitalDistrictsAnalyzer
// XP2 pending 0x20bb750
void GameCore::AI::AllCapitalDistrictsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bb750: cmp    QWORD PTR [rsi+0x80],0x0
    0x20bb758: je     20bb765
    0x20bb75a: mov    QWORD PTR [rsi+0xd0],0x0
    0x20bb765: ret
    */
    throw "TODO: reconstruct 0x20bb750";
}
// XP2 pending 0x20bb770
bool GameCore::AI::AllCapitalDistrictsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bb770: push   r15
    0x20bb772: push   r14
    0x20bb774: push   r13
    0x20bb776: push   r12
    0x20bb778: push   rbx
    0x20bb779: sub    rsp,0x20
    0x20bb77d: mov    r13,rsi
    0x20bb780: mov    rdi,QWORD PTR [r13+0x80]
    0x20bb787: test   rdi,rdi
    0x20bb78a: je     20bb8bc
    0x20bb790: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20bb795: mov    rdi,rax
    0x20bb798: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20bb79d: mov    r14,rax
    0x20bb7a0: mov    ebx,DWORD PTR [r13+0xd0]
    0x20bb7a7: mov    rdi,r14
    0x20bb7aa: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20bb7af: mov    rdi,rax
    0x20bb7b2: call   1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20bb7b7: cmp    ebx,eax
    0x20bb7b9: jge    20bb8bc
    0x20bb7bf: lea    r15,[rsp+0x8]
    0x20bb7c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20bb7d0: mov    rdi,r14
    0x20bb7d3: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20bb7d8: movsxd rsi,DWORD PTR [r13+0xd0]
    0x20bb7df: mov    rdi,rax
    0x20bb7e2: call   1f725a0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x20bb7e7: mov    rdi,r15
    0x20bb7ea: mov    rsi,rax
    0x20bb7ed: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x20bb7f2: mov    rdi,r15
    0x20bb7f5: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x20bb7fa: mov    rbx,rax
    0x20bb7fd: test   rbx,rbx
    0x20bb800: je     20bb888
    0x20bb806: mov    rdi,rbx
    0x20bb809: call   1ef4ec0 <GameCore::City::Instance::IsCapital() const@plt>
    0x20bb80e: test   al,al
    0x20bb810: je     20bb888
    0x20bb812: mov    rdi,rbx
    0x20bb815: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20bb81a: mov    r12,rax
    0x20bb81d: mov    rdi,r12
    0x20bb820: call   1e69580 <GameCore::City::Districts::GetList() const@plt>
    0x20bb825: mov    rdi,r15
    0x20bb828: mov    rsi,rax
    0x20bb82b: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x20bb830: mov    ebx,DWORD PTR [r13+0xd4]
    0x20bb837: mov    rdi,r15
    0x20bb83a: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20bb83f: cmp    ebx,eax
    0x20bb841: jae    20bb880
    0x20bb843: movsxd rsi,DWORD PTR [r13+0xd4]
    0x20bb84a: lea    eax,[rsi+0x1]
    0x20bb84d: mov    DWORD PTR [r13+0xd4],eax
    0x20bb854: mov    rdi,r15
    0x20bb857: call   1f2b4b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20bb85c: mov    esi,DWORD PTR [rax]
    0x20bb85e: mov    rdi,r12
    0x20bb861: call   1f03be0 <GameCore::City::Districts::GetDistrictByID(unsigned int) const@plt>
    0x20bb866: mov    rbx,rax
    0x20bb869: mov    rdi,rbx
    0x20bb86c: call   1e78370 <GameCore::District::Instance::IsMarkedForDelete() const@plt>
    0x20bb871: test   al,al
    0x20bb873: jne    20bb830
    0x20bb875: jmp    20bb8cc
    0x20bb877: nop    WORD PTR [rax+rax*1+0x0]
    0x20bb880: mov    rdi,r15
    0x20bb883: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20bb888: mov    ebx,DWORD PTR [r13+0xd0]
    0x20bb88f: add    ebx,0x1
    0x20bb892: mov    DWORD PTR [r13+0xd0],ebx
    0x20bb899: mov    DWORD PTR [r13+0xd4],0x0
    0x20bb8a4: mov    rdi,r14
    0x20bb8a7: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20bb8ac: mov    rdi,rax
    0x20bb8af: call   1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20bb8b4: cmp    ebx,eax
    0x20bb8b6: jl     20bb7d0
    0x20bb8bc: xor    eax,eax
    0x20bb8be: add    rsp,0x20
    0x20bb8c2: pop    rbx
    0x20bb8c3: pop    r12
    0x20bb8c5: pop    r13
    0x20bb8c7: pop    r14
    0x20bb8c9: pop    r15
    0x20bb8cb: ret
    0x20bb8cc: mov    QWORD PTR [r13+0x78],rbx
    0x20bb8d0: lea    rdi,[rsp+0x8]
    0x20bb8d5: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20bb8da: mov    al,0x1
    0x20bb8dc: jmp    20bb8be
    0x20bb8de: mov    rbx,rax
    0x20bb8e1: lea    rdi,[rsp+0x8]
    0x20bb8e6: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20bb8eb: mov    rdi,rbx
    0x20bb8ee: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20bb770";
}
// XP2 pending 0x20bb900
void GameCore::AI::AllCapitalDistrictsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bb900: mov    QWORD PTR [rsi+0x78],0x0
    0x20bb908: ret
    */
    throw "TODO: reconstruct 0x20bb900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AllCitiesAnalyzer
// XP2 pending 0x20bb910
void GameCore::AI::AllCitiesAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bb910: mov    QWORD PTR [rsi+0x70],0x0
    0x20bb918: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bb91f: cmp    QWORD PTR [rsi+0x80],0x0
    0x20bb927: je     20bb933
    0x20bb929: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bb933: ret
    */
    throw "TODO: reconstruct 0x20bb910";
}
// XP2 pending 0x20bb940
bool GameCore::AI::AllCitiesAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bb940: push   rbp
    0x20bb941: push   r15
    0x20bb943: push   r14
    0x20bb945: push   rbx
    0x20bb946: push   rax
    0x20bb947: mov    rbx,rsi
    0x20bb94a: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bb951: test   rdi,rdi
    0x20bb954: je     20bb9e6
    0x20bb95a: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20bb95f: mov    rdi,rax
    0x20bb962: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20bb967: mov    r14,rax
    0x20bb96a: mov    ebp,DWORD PTR [rbx+0xd0]
    0x20bb970: mov    rdi,r14
    0x20bb973: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20bb978: mov    rdi,rax
    0x20bb97b: call   1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20bb980: cmp    ebp,eax
    0x20bb982: jge    20bb9e6
    0x20bb984: mov    r15,rsp
    0x20bb987: nop    WORD PTR [rax+rax*1+0x0]
    0x20bb990: mov    rdi,r14
    0x20bb993: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20bb998: movsxd rsi,DWORD PTR [rbx+0xd0]
    0x20bb99f: lea    ecx,[rsi+0x1]
    0x20bb9a2: mov    DWORD PTR [rbx+0xd0],ecx
    0x20bb9a8: mov    rdi,rax
    0x20bb9ab: call   1f725a0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x20bb9b0: mov    rdi,r15
    0x20bb9b3: mov    rsi,rax
    0x20bb9b6: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x20bb9bb: mov    rdi,r15
    0x20bb9be: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x20bb9c3: mov    QWORD PTR [rbx+0x70],rax
    0x20bb9c7: test   rax,rax
    0x20bb9ca: jne    20bb9f3
    0x20bb9cc: mov    ebp,DWORD PTR [rbx+0xd0]
    0x20bb9d2: mov    rdi,r14
    0x20bb9d5: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20bb9da: mov    rdi,rax
    0x20bb9dd: call   1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20bb9e2: cmp    ebp,eax
    0x20bb9e4: jl     20bb990
    0x20bb9e6: xor    eax,eax
    0x20bb9e8: add    rsp,0x8
    0x20bb9ec: pop    rbx
    0x20bb9ed: pop    r14
    0x20bb9ef: pop    r15
    0x20bb9f1: pop    rbp
    0x20bb9f2: ret
    0x20bb9f3: mov    al,0x1
    0x20bb9f5: jmp    20bb9e8
    */
    throw "TODO: reconstruct 0x20bb940";
}
// XP2 pending 0x20bba00
void GameCore::AI::AllCitiesAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bba00: mov    QWORD PTR [rsi+0x70],0x0
    0x20bba08: ret
    */
    throw "TODO: reconstruct 0x20bba00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AllDistrictsAnalyzer
// XP2 pending 0x20bba10
void GameCore::AI::AllDistrictsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bba10: cmp    QWORD PTR [rsi+0x80],0x0
    0x20bba18: je     20bba25
    0x20bba1a: mov    QWORD PTR [rsi+0xd0],0x0
    0x20bba25: ret
    */
    throw "TODO: reconstruct 0x20bba10";
}
// XP2 pending 0x20bba30
bool GameCore::AI::AllDistrictsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bba30: push   r15
    0x20bba32: push   r14
    0x20bba34: push   r13
    0x20bba36: push   r12
    0x20bba38: push   rbx
    0x20bba39: sub    rsp,0x20
    0x20bba3d: mov    r13,rsi
    0x20bba40: mov    rdi,QWORD PTR [r13+0x80]
    0x20bba47: test   rdi,rdi
    0x20bba4a: je     20bbb6c
    0x20bba50: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20bba55: mov    rdi,rax
    0x20bba58: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20bba5d: mov    r14,rax
    0x20bba60: mov    ebx,DWORD PTR [r13+0xd0]
    0x20bba67: mov    rdi,r14
    0x20bba6a: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20bba6f: mov    rdi,rax
    0x20bba72: call   1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20bba77: cmp    ebx,eax
    0x20bba79: jge    20bbb6c
    0x20bba7f: lea    r15,[rsp+0x8]
    0x20bba84: mov    rdi,r14
    0x20bba87: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20bba8c: movsxd rsi,DWORD PTR [r13+0xd0]
    0x20bba93: mov    rdi,rax
    0x20bba96: call   1f725a0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x20bba9b: mov    rdi,r15
    0x20bba9e: mov    rsi,rax
    0x20bbaa1: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x20bbaa6: mov    rdi,r15
    0x20bbaa9: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x20bbaae: test   rax,rax
    0x20bbab1: je     20bbb38
    0x20bbab7: mov    rdi,rax
    0x20bbaba: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20bbabf: mov    r12,rax
    0x20bbac2: mov    rdi,r12
    0x20bbac5: call   1e69580 <GameCore::City::Districts::GetList() const@plt>
    0x20bbaca: mov    rdi,r15
    0x20bbacd: mov    rsi,rax
    0x20bbad0: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x20bbad5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20bbae0: mov    ebx,DWORD PTR [r13+0xd4]
    0x20bbae7: mov    rdi,r15
    0x20bbaea: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20bbaef: cmp    ebx,eax
    0x20bbaf1: jae    20bbb30
    0x20bbaf3: movsxd rsi,DWORD PTR [r13+0xd4]
    0x20bbafa: lea    eax,[rsi+0x1]
    0x20bbafd: mov    DWORD PTR [r13+0xd4],eax
    0x20bbb04: mov    rdi,r15
    0x20bbb07: call   1f2b4b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20bbb0c: mov    esi,DWORD PTR [rax]
    0x20bbb0e: mov    rdi,r12
    0x20bbb11: call   1f03be0 <GameCore::City::Districts::GetDistrictByID(unsigned int) const@plt>
    0x20bbb16: mov    rbx,rax
    0x20bbb19: mov    rdi,rbx
    0x20bbb1c: call   1e78370 <GameCore::District::Instance::IsMarkedForDelete() const@plt>
    0x20bbb21: test   al,al
    0x20bbb23: jne    20bbae0
    0x20bbb25: jmp    20bbb7c
    0x20bbb27: nop    WORD PTR [rax+rax*1+0x0]
    0x20bbb30: mov    rdi,r15
    0x20bbb33: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20bbb38: mov    ebx,DWORD PTR [r13+0xd0]
    0x20bbb3f: add    ebx,0x1
    0x20bbb42: mov    DWORD PTR [r13+0xd0],ebx
    0x20bbb49: mov    DWORD PTR [r13+0xd4],0x0
    0x20bbb54: mov    rdi,r14
    0x20bbb57: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20bbb5c: mov    rdi,rax
    0x20bbb5f: call   1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20bbb64: cmp    ebx,eax
    0x20bbb66: jl     20bba84
    0x20bbb6c: xor    eax,eax
    0x20bbb6e: add    rsp,0x20
    0x20bbb72: pop    rbx
    0x20bbb73: pop    r12
    0x20bbb75: pop    r13
    0x20bbb77: pop    r14
    0x20bbb79: pop    r15
    0x20bbb7b: ret
    0x20bbb7c: mov    QWORD PTR [r13+0x78],rbx
    0x20bbb80: lea    rdi,[rsp+0x8]
    0x20bbb85: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20bbb8a: mov    al,0x1
    0x20bbb8c: jmp    20bbb6e
    0x20bbb8e: mov    rbx,rax
    0x20bbb91: lea    rdi,[rsp+0x8]
    0x20bbb96: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20bbb9b: mov    rdi,rbx
    0x20bbb9e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20bba30";
}
// XP2 pending 0x20bbbb0
void GameCore::AI::AllDistrictsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bbbb0: mov    QWORD PTR [rsi+0x78],0x0
    0x20bbbb8: ret
    */
    throw "TODO: reconstruct 0x20bbbb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AllPlayersAnalyzer
// XP2 pending 0x20bbbc0
void GameCore::AI::AllPlayersAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bbbc0: cmp    QWORD PTR [rsi+0x80],0x0
    0x20bbbc8: setne  BYTE PTR [rsi+0xcc]
    0x20bbbcf: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bbbd9: ret
    */
    throw "TODO: reconstruct 0x20bbbc0";
}
// XP2 pending 0x20bbbe0
bool GameCore::AI::AllPlayersAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bbbe0: push   r14
    0x20bbbe2: push   rbx
    0x20bbbe3: push   rax
    0x20bbbe4: mov    r14,rsi
    0x20bbbe7: cmp    BYTE PTR [r14+0xcc],0x0
    0x20bbbef: je     20bbc08
    0x20bbbf1: mov    DWORD PTR [r14+0xd0],0x40
    0x20bbbfc: mov    BYTE PTR [r14+0xcc],0x0
    0x20bbc04: mov    al,0x1
    0x20bbc06: jmp    20bbc85
    0x20bbc08: mov    ebx,DWORD PTR [r14+0xd0]
    0x20bbc0f: cmp    ebx,0x3f
    0x20bbc12: jg     20bbc83
    0x20bbc14: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20bbc20: lea    eax,[rbx+0x1]
    0x20bbc23: mov    DWORD PTR [r14+0xd0],eax
    0x20bbc2a: cmp    DWORD PTR [r14+0x40],0xffffffff
    0x20bbc2f: je     20bbc46
    0x20bbc31: mov    rdi,QWORD PTR [r14+0x80]
    0x20bbc38: test   rdi,rdi
    0x20bbc3b: je     20bbc46
    0x20bbc3d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20bbc42: cmp    eax,ebx
    0x20bbc44: jne    20bbc77
    0x20bbc46: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20bbc4b: mov    rdi,rax
    0x20bbc4e: mov    esi,ebx
    0x20bbc50: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x20bbc55: test   al,al
    0x20bbc57: je     20bbc77
    0x20bbc59: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20bbc5e: mov    rdi,rax
    0x20bbc61: mov    esi,ebx
    0x20bbc63: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20bbc68: mov    rbx,rax
    0x20bbc6b: mov    rdi,rbx
    0x20bbc6e: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x20bbc73: test   al,al
    0x20bbc75: jne    20bbc8d
    0x20bbc77: mov    ebx,DWORD PTR [r14+0xd0]
    0x20bbc7e: cmp    ebx,0x40
    0x20bbc81: jl     20bbc20
    0x20bbc83: xor    eax,eax
    0x20bbc85: add    rsp,0x8
    0x20bbc89: pop    rbx
    0x20bbc8a: pop    r14
    0x20bbc8c: ret
    0x20bbc8d: mov    QWORD PTR [r14+0x80],rbx
    0x20bbc94: mov    al,0x1
    0x20bbc96: jmp    20bbc85
    */
    throw "TODO: reconstruct 0x20bbbe0";
}
// XP2 pending 0x20bbca0
void GameCore::AI::AllPlayersAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bbca0: mov    QWORD PTR [rsi+0x80],0x0
    0x20bbcab: ret
    */
    throw "TODO: reconstruct 0x20bbca0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AllUnitsAnalyzer
// XP2 pending 0x20bbcb0
void GameCore::AI::AllUnitsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bbcb0: mov    QWORD PTR [rsi+0x90],0x0
    0x20bbcbb: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bbcc2: cmp    QWORD PTR [rsi+0x80],0x0
    0x20bbcca: je     20bbce1
    0x20bbccc: mov    QWORD PTR [rsi+0xd0],0x0
    0x20bbcd7: mov    DWORD PTR [rsi+0xd8],0x0
    0x20bbce1: ret
    */
    throw "TODO: reconstruct 0x20bbcb0";
}
// XP2 pending 0x20bbcf0
bool GameCore::AI::AllUnitsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bbcf0: push   rbp
    0x20bbcf1: push   r15
    0x20bbcf3: push   r14
    0x20bbcf5: push   r13
    0x20bbcf7: push   r12
    0x20bbcf9: push   rbx
    0x20bbcfa: push   rax
    0x20bbcfb: mov    rbx,rsi
    0x20bbcfe: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bbd05: test   rdi,rdi
    0x20bbd08: je     20bbe16
    0x20bbd0e: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20bbd13: mov    rdi,rax
    0x20bbd16: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20bbd1b: mov    r14,rax
    0x20bbd1e: mov    esi,DWORD PTR [rbx+0xd0]
    0x20bbd24: cmp    esi,0x3f
    0x20bbd27: jg     20bbe16
    0x20bbd2d: mov    r15,rsp
    0x20bbd30: mov    rdi,r14
    0x20bbd33: call   1e32040 <GameCore::AI::CivKnowledge::GetArmyKnowledge(GameCore::PlayerTypes) const@plt>
    0x20bbd38: mov    r12,rax
    0x20bbd3b: mov    ebp,DWORD PTR [rbx+0xd4]
    0x20bbd41: jmp    20bbd69
    0x20bbd43: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20bbd50: mov    DWORD PTR [rbx+0xd8],0x0
    0x20bbd5a: mov    ebp,DWORD PTR [rbx+0xd4]
    0x20bbd60: add    ebp,0x1
    0x20bbd63: mov    DWORD PTR [rbx+0xd4],ebp
    0x20bbd69: mov    rdi,r12
    0x20bbd6c: call   1f620f0 <GameCore::AI::ArmyKnowledge::size() const@plt>
    0x20bbd71: cmp    ebp,eax
    0x20bbd73: jge    20bbdf0
    0x20bbd75: mov    r13d,DWORD PTR [rbx+0xd4]
    0x20bbd7c: nop    DWORD PTR [rax+0x0]
    0x20bbd80: mov    ebp,DWORD PTR [rbx+0xd8]
    0x20bbd86: add    ebp,0x1
    0x20bbd89: mov    DWORD PTR [rbx+0xd8],ebp
    0x20bbd8f: mov    rdi,r12
    0x20bbd92: mov    esi,r13d
    0x20bbd95: call   1e99970 <GameCore::AI::ArmyKnowledge::operator[](unsigned int) const@plt>
    0x20bbd9a: cmp    ebp,eax
    0x20bbd9c: jge    20bbd50
    0x20bbd9e: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bbda5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20bbdaa: mov    ebp,eax
    0x20bbdac: mov    edx,DWORD PTR [rbx+0xd8]
    0x20bbdb2: mov    rdi,r12
    0x20bbdb5: mov    esi,r13d
    0x20bbdb8: call   1e92bc0 <GameCore::AI::ArmyKnowledge::GetUnit(unsigned int, unsigned int) const@plt>
    0x20bbdbd: mov    rdi,r15
    0x20bbdc0: mov    esi,ebp
    0x20bbdc2: mov    edx,eax
    0x20bbdc4: call   1fb3c20 <GameCore::Player::UnitID::UnitID(GameCore::PlayerTypes, unsigned int)@plt>
    0x20bbdc9: mov    rdi,r15
    0x20bbdcc: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x20bbdd1: mov    QWORD PTR [rbx+0x90],rax
    0x20bbdd8: test   rax,rax
    0x20bbddb: je     20bbd80
    0x20bbddd: mov    rdi,rax
    0x20bbde0: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x20bbde5: test   al,al
    0x20bbde7: jne    20bbd80
    0x20bbde9: jmp    20bbe1a
    0x20bbdeb: nop    DWORD PTR [rax+rax*1+0x0]
    0x20bbdf0: mov    DWORD PTR [rbx+0xd4],0x0
    0x20bbdfa: mov    ecx,DWORD PTR [rbx+0xd0]
    0x20bbe00: lea    esi,[rcx+0x1]
    0x20bbe03: mov    DWORD PTR [rbx+0xd0],esi
    0x20bbe09: xor    eax,eax
    0x20bbe0b: cmp    ecx,0x3f
    0x20bbe0e: jl     20bbd30
    0x20bbe14: jmp    20bbe1c
    0x20bbe16: xor    eax,eax
    0x20bbe18: jmp    20bbe1c
    0x20bbe1a: mov    al,0x1
    0x20bbe1c: add    rsp,0x8
    0x20bbe20: pop    rbx
    0x20bbe21: pop    r12
    0x20bbe23: pop    r13
    0x20bbe25: pop    r14
    0x20bbe27: pop    r15
    0x20bbe29: pop    rbp
    0x20bbe2a: ret
    */
    throw "TODO: reconstruct 0x20bbcf0";
}
// XP2 pending 0x20bbe30
void GameCore::AI::AllUnitsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bbe30: mov    QWORD PTR [rsi+0x90],0x0
    0x20bbe3b: ret
    */
    throw "TODO: reconstruct 0x20bbe30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AllianceCitiesAnalyzer
// XP2 pending 0x20bbe40
void GameCore::AI::AllianceCitiesAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bbe40: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bbe47: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bbe51: ret
    */
    throw "TODO: reconstruct 0x20bbe40";
}
// XP2 pending 0x20bbe60
bool GameCore::AI::AllianceCitiesAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bbe60: push   rbp
    0x20bbe61: push   r14
    0x20bbe63: push   rbx
    0x20bbe64: mov    rbx,rsi
    0x20bbe67: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bbe6e: test   rdi,rdi
    0x20bbe71: je     20bbee2
    0x20bbe73: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20bbe77: je     20bbee2
    0x20bbe79: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20bbe7e: mov    r14,rax
    0x20bbe81: mov    ebp,DWORD PTR [rbx+0xd0]
    0x20bbe87: mov    rdi,r14
    0x20bbe8a: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x20bbe8f: mov    rdi,rax
    0x20bbe92: call   1e36d80 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::GetLastIndex() const@plt>
    0x20bbe97: cmp    ebp,eax
    0x20bbe99: jg     20bbee2
    0x20bbe9b: nop    DWORD PTR [rax+rax*1+0x0]
    0x20bbea0: mov    rdi,r14
    0x20bbea3: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x20bbea8: mov    esi,DWORD PTR [rbx+0xd0]
    0x20bbeae: lea    ecx,[rsi+0x1]
    0x20bbeb1: mov    DWORD PTR [rbx+0xd0],ecx
    0x20bbeb7: mov    rdi,rax
    0x20bbeba: call   1e8c0b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::GetAtIndex(int) const@plt>
    0x20bbebf: mov    QWORD PTR [rbx+0x70],rax
    0x20bbec3: test   rax,rax
    0x20bbec6: jne    20bbee9
    0x20bbec8: mov    ebp,DWORD PTR [rbx+0xd0]
    0x20bbece: mov    rdi,r14
    0x20bbed1: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x20bbed6: mov    rdi,rax
    0x20bbed9: call   1e36d80 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::GetLastIndex() const@plt>
    0x20bbede: cmp    ebp,eax
    0x20bbee0: jle    20bbea0
    0x20bbee2: xor    eax,eax
    0x20bbee4: pop    rbx
    0x20bbee5: pop    r14
    0x20bbee7: pop    rbp
    0x20bbee8: ret
    0x20bbee9: mov    al,0x1
    0x20bbeeb: jmp    20bbee4
    */
    throw "TODO: reconstruct 0x20bbe60";
}
// XP2 pending 0x20bbef0
void GameCore::AI::AllianceCitiesAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bbef0: mov    QWORD PTR [rsi+0x70],0x0
    0x20bbef8: ret
    */
    throw "TODO: reconstruct 0x20bbef0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AllianceCombatsAnalyzer
// XP2 pending 0x20bbf00
void GameCore::AI::AllianceCombatsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bbf00: push   rbx
    0x20bbf01: mov    rbx,rsi
    0x20bbf04: cmp    QWORD PTR [rbx+0x80],0x0
    0x20bbf0c: jne    20bbf2d
    0x20bbf0e: mov    rdi,QWORD PTR [rbx+0x90]
    0x20bbf15: test   rdi,rdi
    0x20bbf18: je     20bbf2d
    0x20bbf1a: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x20bbf1f: mov    edi,eax
    0x20bbf21: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20bbf26: mov    QWORD PTR [rbx+0x80],rax
    0x20bbf2d: mov    DWORD PTR [rbx+0xd0],0xffffffff
    0x20bbf37: pop    rbx
    0x20bbf38: ret
    */
    throw "TODO: reconstruct 0x20bbf00";
}
// XP2 pending 0x20bbf40
bool GameCore::AI::AllianceCombatsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bbf40: push   rbp
    0x20bbf41: push   r15
    0x20bbf43: push   r14
    0x20bbf45: push   r13
    0x20bbf47: push   r12
    0x20bbf49: push   rbx
    0x20bbf4a: push   rax
    0x20bbf4b: mov    r15,rsi
    0x20bbf4e: mov    rdi,QWORD PTR [r15+0x80]
    0x20bbf55: test   rdi,rdi
    0x20bbf58: je     20bc04c
    0x20bbf5e: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20bbf63: mov    rdi,rax
    0x20bbf66: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20bbf6b: mov    r14,rax
    0x20bbf6e: mov    ebx,DWORD PTR [r15+0xd0]
    0x20bbf75: add    ebx,0x1
    0x20bbf78: mov    DWORD PTR [r15+0xd0],ebx
    0x20bbf7f: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20bbf84: mov    rdi,rax
    0x20bbf87: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x20bbf8c: cmp    ebx,eax
    0x20bbf8e: jge    20bc04c
    0x20bbf94: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20bbfa0: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20bbfa5: mov    rdi,rax
    0x20bbfa8: call   1e9b910 <GameCore::Player::Manager::GetAliveIDs() const@plt>
    0x20bbfad: mov    r12,rax
    0x20bbfb0: mov    rdi,r12
    0x20bbfb3: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20bbfb8: mov    rbx,rax
    0x20bbfbb: mov    rdi,r12
    0x20bbfbe: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20bbfc3: mov    r12,rax
    0x20bbfc6: cmp    rbx,r12
    0x20bbfc9: je     20bc026
    0x20bbfcb: xor    r13d,r13d
    0x20bbfce: xchg   ax,ax
    0x20bbfd0: mov    ebp,DWORD PTR [rbx]
    0x20bbfd2: mov    rdi,QWORD PTR [r15+0x80]
    0x20bbfd9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20bbfde: cmp    ebp,eax
    0x20bbfe0: je     20bc018
    0x20bbfe2: mov    rdi,QWORD PTR [r15+0x80]
    0x20bbfe9: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20bbfee: mov    esi,DWORD PTR [rbx]
    0x20bbff0: mov    rdi,rax
    0x20bbff3: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x20bbff8: test   al,al
    0x20bbffa: je     20bc018
    0x20bbffc: mov    esi,DWORD PTR [rbx]
    0x20bbffe: mov    rdi,r14
    0x20bc001: call   1e32040 <GameCore::AI::CivKnowledge::GetArmyKnowledge(GameCore::PlayerTypes) const@plt>
    0x20bc006: mov    esi,DWORD PTR [r15+0xd0]
    0x20bc00d: mov    rdi,rax
    0x20bc010: call   1e99970 <GameCore::AI::ArmyKnowledge::operator[](unsigned int) const@plt>
    0x20bc015: add    r13d,eax
    0x20bc018: add    rbx,0x4
    0x20bc01c: cmp    r12,rbx
    0x20bc01f: jne    20bbfd0
    0x20bc021: test   r13d,r13d
    0x20bc024: jne    20bc05d
    0x20bc026: mov    ebx,DWORD PTR [r15+0xd0]
    0x20bc02d: add    ebx,0x1
    0x20bc030: mov    DWORD PTR [r15+0xd0],ebx
    0x20bc037: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20bc03c: mov    rdi,rax
    0x20bc03f: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x20bc044: cmp    ebx,eax
    0x20bc046: jl     20bbfa0
    0x20bc04c: xor    eax,eax
    0x20bc04e: add    rsp,0x8
    0x20bc052: pop    rbx
    0x20bc053: pop    r12
    0x20bc055: pop    r13
    0x20bc057: pop    r14
    0x20bc059: pop    r15
    0x20bc05b: pop    rbp
    0x20bc05c: ret
    0x20bc05d: mov    eax,DWORD PTR [r15+0xd0]
    0x20bc064: mov    DWORD PTR [r15+0x5c],eax
    0x20bc068: mov    DWORD PTR [r15+0x8],r13d
    0x20bc06c: mov    al,0x1
    0x20bc06e: jmp    20bc04e
    */
    throw "TODO: reconstruct 0x20bbf40";
}
// XP2 pending 0x20bc070
void GameCore::AI::AllianceCombatsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc070: mov    DWORD PTR [rsi+0x5c],0xffffffff
    0x20bc077: mov    DWORD PTR [rsi+0x8],0x0
    0x20bc07e: ret
    */
    throw "TODO: reconstruct 0x20bc070";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AlliancePlayersAnalyzer
// XP2 pending 0x20bc080
void GameCore::AI::AlliancePlayersAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc080: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bc087: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bc091: ret
    */
    throw "TODO: reconstruct 0x20bc080";
}
// XP2 pending 0x20bc0a0
bool GameCore::AI::AlliancePlayersAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc0a0: cmp    QWORD PTR [rsi+0x80],0x0
    0x20bc0a8: je     20bc0bc
    0x20bc0aa: cmp    DWORD PTR [rsi+0x40],0xffffffff
    0x20bc0ae: je     20bc0bf
    0x20bc0b0: cmp    BYTE PTR [rsi+0xcc],0x0
    0x20bc0b7: je     20bc0c2
    0x20bc0b9: xor    eax,eax
    0x20bc0bb: ret
    0x20bc0bc: xor    eax,eax
    0x20bc0be: ret
    0x20bc0bf: xor    eax,eax
    0x20bc0c1: ret
    0x20bc0c2: mov    BYTE PTR [rsi+0xcc],0x1
    0x20bc0c9: mov    al,0x1
    0x20bc0cb: ret
    */
    throw "TODO: reconstruct 0x20bc0a0";
}
// XP2 pending 0x20bc0d0
void GameCore::AI::AlliancePlayersAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc0d0: ret
    */
    throw "TODO: reconstruct 0x20bc0d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AllianceTradeRoutesAnalyzer
// XP2 pending 0x20bc140
void GameCore::AI::AllianceTradeRoutesAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc140: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bc147: ret
    */
    throw "TODO: reconstruct 0x20bc140";
}
// XP2 pending 0x20bc150
bool GameCore::AI::AllianceTradeRoutesAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc150: cmp    QWORD PTR [rsi+0x80],0x0
    0x20bc158: je     20bc16c
    0x20bc15a: cmp    DWORD PTR [rsi+0x40],0xffffffff
    0x20bc15e: je     20bc16f
    0x20bc160: cmp    BYTE PTR [rsi+0xcc],0x0
    0x20bc167: je     20bc172
    0x20bc169: xor    eax,eax
    0x20bc16b: ret
    0x20bc16c: xor    eax,eax
    0x20bc16e: ret
    0x20bc16f: xor    eax,eax
    0x20bc171: ret
    0x20bc172: mov    BYTE PTR [rsi+0xcc],0x1
    0x20bc179: mov    al,0x1
    0x20bc17b: ret
    */
    throw "TODO: reconstruct 0x20bc150";
}
// XP2 pending 0x20bc180
void GameCore::AI::AllianceTradeRoutesAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc180: ret
    */
    throw "TODO: reconstruct 0x20bc180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AllianceTrainedUnitsAnalyzer
// XP2 pending 0x20bc0e0
void GameCore::AI::AllianceTrainedUnitsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc0e0: mov    QWORD PTR [rsi+0x90],0x0
    0x20bc0eb: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bc0f2: ret
    */
    throw "TODO: reconstruct 0x20bc0e0";
}
// XP2 pending 0x20bc100
bool GameCore::AI::AllianceTrainedUnitsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc100: cmp    QWORD PTR [rsi+0x80],0x0
    0x20bc108: je     20bc11c
    0x20bc10a: cmp    DWORD PTR [rsi+0x40],0xffffffff
    0x20bc10e: je     20bc11f
    0x20bc110: cmp    BYTE PTR [rsi+0xcc],0x0
    0x20bc117: je     20bc122
    0x20bc119: xor    eax,eax
    0x20bc11b: ret
    0x20bc11c: xor    eax,eax
    0x20bc11e: ret
    0x20bc11f: xor    eax,eax
    0x20bc121: ret
    0x20bc122: mov    BYTE PTR [rsi+0xcc],0x1
    0x20bc129: mov    al,0x1
    0x20bc12b: ret
    */
    throw "TODO: reconstruct 0x20bc100";
}
// XP2 pending 0x20bc130
void GameCore::AI::AllianceTrainedUnitsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc130: ret
    */
    throw "TODO: reconstruct 0x20bc130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AllianceUnitsAnalyzer
// XP2 pending 0x20bc190
void GameCore::AI::AllianceUnitsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc190: mov    QWORD PTR [rsi+0x90],0x0
    0x20bc19b: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bc1a2: cmp    QWORD PTR [rsi+0x80],0x0
    0x20bc1aa: je     20bc1c1
    0x20bc1ac: mov    QWORD PTR [rsi+0xd0],0x0
    0x20bc1b7: mov    DWORD PTR [rsi+0xd8],0x0
    0x20bc1c1: ret
    */
    throw "TODO: reconstruct 0x20bc190";
}
// XP2 pending 0x20bc1d0
bool GameCore::AI::AllianceUnitsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc1d0: push   rbp
    0x20bc1d1: push   rbx
    0x20bc1d2: push   rax
    0x20bc1d3: mov    rbx,rsi
    0x20bc1d6: cmp    QWORD PTR [rbx+0x80],0x0
    0x20bc1de: je     20bc28d
    0x20bc1e4: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20bc1e8: je     20bc28d
    0x20bc1ee: cmp    BYTE PTR [rbx+0xcc],0x0
    0x20bc1f5: jne    20bc28d
    0x20bc1fb: mov    ebp,DWORD PTR [rbx+0xd0]
    0x20bc201: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bc208: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20bc20d: mov    rdi,rax
    0x20bc210: call   1f34760 <GameCore::Player::Units::GetList() const@plt>
    0x20bc215: mov    rdi,rax
    0x20bc218: call   1f8d030 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::GetLastIndex() const@plt>
    0x20bc21d: cmp    ebp,eax
    0x20bc21f: jg     20bc28d
    0x20bc221: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20bc230: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bc237: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20bc23c: mov    rdi,rax
    0x20bc23f: call   1f34760 <GameCore::Player::Units::GetList() const@plt>
    0x20bc244: mov    esi,DWORD PTR [rbx+0xd0]
    0x20bc24a: lea    ecx,[rsi+0x1]
    0x20bc24d: mov    DWORD PTR [rbx+0xd0],ecx
    0x20bc253: mov    rdi,rax
    0x20bc256: call   1e543c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::GetAtIndex(int) const@plt>
    0x20bc25b: mov    QWORD PTR [rbx+0x90],rax
    0x20bc262: test   rax,rax
    0x20bc265: jne    20bc296
    0x20bc267: mov    ebp,DWORD PTR [rbx+0xd0]
    0x20bc26d: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bc274: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20bc279: mov    rdi,rax
    0x20bc27c: call   1f34760 <GameCore::Player::Units::GetList() const@plt>
    0x20bc281: mov    rdi,rax
    0x20bc284: call   1f8d030 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::GetLastIndex() const@plt>
    0x20bc289: cmp    ebp,eax
    0x20bc28b: jle    20bc230
    0x20bc28d: xor    eax,eax
    0x20bc28f: add    rsp,0x8
    0x20bc293: pop    rbx
    0x20bc294: pop    rbp
    0x20bc295: ret
    0x20bc296: mov    al,0x1
    0x20bc298: jmp    20bc28f
    */
    throw "TODO: reconstruct 0x20bc1d0";
}
// XP2 pending 0x20bc2a0
void GameCore::AI::AllianceUnitsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc2a0: mov    QWORD PTR [rsi+0x90],0x0
    0x20bc2ab: ret
    */
    throw "TODO: reconstruct 0x20bc2a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityDistrictsAnalyzer
// XP2 pending 0x20bc2b0
void GameCore::AI::CityDistrictsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc2b0: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bc2b7: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bc2c1: ret
    */
    throw "TODO: reconstruct 0x20bc2b0";
}
// XP2 pending 0x20bc2d0
bool GameCore::AI::CityDistrictsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc2d0: push   rbp
    0x20bc2d1: push   r14
    0x20bc2d3: push   rbx
    0x20bc2d4: mov    rbx,rsi
    0x20bc2d7: mov    rdi,QWORD PTR [rbx+0x70]
    0x20bc2db: test   rdi,rdi
    0x20bc2de: je     20bc373
    0x20bc2e4: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20bc2e9: xor    r14d,r14d
    0x20bc2ec: xor    esi,esi
    0x20bc2ee: xor    edx,edx
    0x20bc2f0: xor    ecx,ecx
    0x20bc2f2: xor    r8d,r8d
    0x20bc2f5: xor    r9d,r9d
    0x20bc2f8: mov    rdi,rax
    0x20bc2fb: call   1fb89f0 <GameCore::City::Districts::GetNumDistricts(bool, bool, bool, bool, bool) const@plt>
    0x20bc300: mov    ebp,eax
    0x20bc302: cmp    DWORD PTR [rbx+0xd0],ebp
    0x20bc308: jge    20bc376
    0x20bc30a: nop    WORD PTR [rax+rax*1+0x0]
    0x20bc310: mov    rdi,QWORD PTR [rbx+0x70]
    0x20bc314: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20bc319: mov    esi,DWORD PTR [rbx+0xd0]
    0x20bc31f: lea    ecx,[rsi+0x1]
    0x20bc322: mov    DWORD PTR [rbx+0xd0],ecx
    0x20bc328: mov    rdi,rax
    0x20bc32b: call   1e74c80 <GameCore::City::Districts::GetDistrictByIndex(unsigned int) const@plt>
    0x20bc330: mov    QWORD PTR [rbx+0x78],rax
    0x20bc334: test   rax,rax
    0x20bc337: je     20bc360
    0x20bc339: mov    rdi,rax
    0x20bc33c: call   1fa72e0 <GameCore::District::Instance::GetPlot() const@plt>
    0x20bc341: mov    QWORD PTR [rbx+0x88],rax
    0x20bc348: cmp    QWORD PTR [rbx+0x78],0x0
    0x20bc34d: jne    20bc37e
    0x20bc34f: cmp    DWORD PTR [rbx+0xd0],ebp
    0x20bc355: jl     20bc310
    0x20bc357: jmp    20bc373
    0x20bc359: nop    DWORD PTR [rax+0x0]
    0x20bc360: mov    QWORD PTR [rbx+0x88],0x0
    0x20bc36b: cmp    DWORD PTR [rbx+0xd0],ebp
    0x20bc371: jl     20bc310
    0x20bc373: xor    r14d,r14d
    0x20bc376: mov    eax,r14d
    0x20bc379: pop    rbx
    0x20bc37a: pop    r14
    0x20bc37c: pop    rbp
    0x20bc37d: ret
    0x20bc37e: mov    r14b,0x1
    0x20bc381: jmp    20bc376
    */
    throw "TODO: reconstruct 0x20bc2d0";
}
// XP2 pending 0x20bc390
void GameCore::AI::CityDistrictsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc390: mov    QWORD PTR [rsi+0x78],0x0
    0x20bc398: mov    QWORD PTR [rsi+0x88],0x0
    0x20bc3a3: ret
    */
    throw "TODO: reconstruct 0x20bc390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityPlotYieldAnalyzer
// XP2 pending 0x20bc3b0
void GameCore::AI::CityPlotYieldAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc3b0: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bc3b7: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bc3c1: ret
    */
    throw "TODO: reconstruct 0x20bc3b0";
}
// XP2 pending 0x20bc3d0
bool GameCore::AI::CityPlotYieldAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc3d0: push   rbp
    0x20bc3d1: push   r15
    0x20bc3d3: push   r14
    0x20bc3d5: push   r12
    0x20bc3d7: push   rbx
    0x20bc3d8: sub    rsp,0x10
    0x20bc3dc: mov    rbx,rsi
    0x20bc3df: cmp    QWORD PTR [rbx+0x70],0x0
    0x20bc3e4: je     20bc465
    0x20bc3e6: call   1f67cc0 <GameCore::City::CityHexspace::GetNumPlots()@plt>
    0x20bc3eb: mov    r12d,eax
    0x20bc3ee: mov    esi,DWORD PTR [rbx+0xd0]
    0x20bc3f4: cmp    esi,r12d
    0x20bc3f7: jge    20bc465
    0x20bc3f9: lea    r14,[rsp+0x8]
    0x20bc3fe: mov    r15,rsp
    0x20bc401: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20bc410: mov    rdi,QWORD PTR [rbx+0x70]
    0x20bc414: lea    eax,[rsi+0x1]
    0x20bc417: mov    DWORD PTR [rbx+0xd0],eax
    0x20bc41d: call   1f0bc30 <GameCore::City::CityHexspace::GetPlotFromCityIndex(GameCore::City::Instance const*, int)@plt>
    0x20bc422: mov    rbp,rax
    0x20bc425: test   rbp,rbp
    0x20bc428: je     20bc45a
    0x20bc42a: mov    rax,QWORD PTR [rbp+0x0]
    0x20bc42e: mov    rdi,rbp
    0x20bc431: call   QWORD PTR [rax+0x38]
    0x20bc434: mov    rdi,r14
    0x20bc437: mov    rsi,rax
    0x20bc43a: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x20bc43f: mov    rsi,QWORD PTR [rbx+0x70]
    0x20bc443: mov    rdi,r15
    0x20bc446: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x20bc44b: mov    rdi,r14
    0x20bc44e: mov    rsi,r15
    0x20bc451: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x20bc456: test   al,al
    0x20bc458: jne    20bc474
    0x20bc45a: mov    esi,DWORD PTR [rbx+0xd0]
    0x20bc460: cmp    esi,r12d
    0x20bc463: jl     20bc410
    0x20bc465: xor    eax,eax
    0x20bc467: add    rsp,0x10
    0x20bc46b: pop    rbx
    0x20bc46c: pop    r12
    0x20bc46e: pop    r14
    0x20bc470: pop    r15
    0x20bc472: pop    rbp
    0x20bc473: ret
    0x20bc474: mov    QWORD PTR [rbx+0x88],rbp
    0x20bc47b: mov    al,0x1
    0x20bc47d: jmp    20bc467
    */
    throw "TODO: reconstruct 0x20bc3d0";
}
// XP2 pending 0x20bc480
void GameCore::AI::CityPlotYieldAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc480: mov    QWORD PTR [rsi+0x88],0x0
    0x20bc48b: ret
    */
    throw "TODO: reconstruct 0x20bc480";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityTrainedUnitsAnalyzer
// XP2 pending 0x20bc490
void GameCore::AI::CityTrainedUnitsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc490: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bc497: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bc4a1: ret
    */
    throw "TODO: reconstruct 0x20bc490";
}
// XP2 pending 0x20bc4b0
bool GameCore::AI::CityTrainedUnitsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc4b0: cmp    QWORD PTR [rsi+0x70],0x0
    0x20bc4b5: je     20bc4c3
    0x20bc4b7: cmp    BYTE PTR [rsi+0xcc],0x0
    0x20bc4be: je     20bc4c6
    0x20bc4c0: xor    eax,eax
    0x20bc4c2: ret
    0x20bc4c3: xor    eax,eax
    0x20bc4c5: ret
    0x20bc4c6: mov    BYTE PTR [rsi+0xcc],0x1
    0x20bc4cd: mov    al,0x1
    0x20bc4cf: ret
    */
    throw "TODO: reconstruct 0x20bc4b0";
}
// XP2 pending 0x20bc4d0
void GameCore::AI::CityTrainedUnitsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc4d0: ret
    */
    throw "TODO: reconstruct 0x20bc4d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::MajorMinorPlayersAnalyzer
// XP2 pending 0x20bc4e0
void GameCore::AI::MajorMinorPlayersAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc4e0: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bc4ea: ret
    */
    throw "TODO: reconstruct 0x20bc4e0";
}
// XP2 pending 0x20bc4f0
bool GameCore::AI::MajorMinorPlayersAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc4f0: push   rbp
    0x20bc4f1: push   r15
    0x20bc4f3: push   r14
    0x20bc4f5: push   r13
    0x20bc4f7: push   r12
    0x20bc4f9: push   rbx
    0x20bc4fa: push   rax
    0x20bc4fb: mov    r13,rsi
    0x20bc4fe: mov    rdi,QWORD PTR [r13+0x80]
    0x20bc505: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20bc50a: mov    rdi,rax
    0x20bc50d: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20bc512: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20bc517: mov    rbp,rax
    0x20bc51a: mov    rdi,rbp
    0x20bc51d: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x20bc522: mov    r14,rax
    0x20bc525: mov    rdi,rbp
    0x20bc528: call   1f089d0 <GameCore::Player::Manager::GetAliveMinors() const@plt>
    0x20bc52d: mov    r15,rax
    0x20bc530: mov    r12d,DWORD PTR [r13+0xd0]
    0x20bc537: mov    rdi,r14
    0x20bc53a: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x20bc53f: mov    ebp,eax
    0x20bc541: mov    rdi,r15
    0x20bc544: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x20bc549: add    eax,ebp
    0x20bc54b: cmp    r12d,eax
    0x20bc54e: jae    20bc5b6
    0x20bc550: mov    ebx,DWORD PTR [r13+0xd0]
    0x20bc557: mov    rdi,r14
    0x20bc55a: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x20bc55f: mov    ebp,DWORD PTR [r13+0xd0]
    0x20bc566: mov    rdi,r14
    0x20bc569: cmp    ebx,eax
    0x20bc56b: jb     20bc577
    0x20bc56d: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x20bc572: sub    ebp,eax
    0x20bc574: mov    rdi,r15
    0x20bc577: mov    esi,ebp
    0x20bc579: call   1f220a0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::operator[](unsigned int) const@plt>
    0x20bc57e: mov    rbp,QWORD PTR [rax]
    0x20bc581: mov    rdi,rbp
    0x20bc584: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x20bc589: test   al,al
    0x20bc58b: jne    20bc5ba
    0x20bc58d: mov    ebx,DWORD PTR [r13+0xd0]
    0x20bc594: add    ebx,0x1
    0x20bc597: mov    DWORD PTR [r13+0xd0],ebx
    0x20bc59e: mov    rdi,r14
    0x20bc5a1: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x20bc5a6: mov    ebp,eax
    0x20bc5a8: mov    rdi,r15
    0x20bc5ab: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x20bc5b0: add    eax,ebp
    0x20bc5b2: cmp    ebx,eax
    0x20bc5b4: jb     20bc550
    0x20bc5b6: xor    eax,eax
    0x20bc5b8: jmp    20bc5c3
    0x20bc5ba: mov    QWORD PTR [r13+0x80],rbp
    0x20bc5c1: mov    al,0x1
    0x20bc5c3: add    rsp,0x8
    0x20bc5c7: pop    rbx
    0x20bc5c8: pop    r12
    0x20bc5ca: pop    r13
    0x20bc5cc: pop    r14
    0x20bc5ce: pop    r15
    0x20bc5d0: pop    rbp
    0x20bc5d1: ret
    */
    throw "TODO: reconstruct 0x20bc4f0";
}
// XP2 pending 0x20bc5e0
void GameCore::AI::MajorMinorPlayersAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc5e0: mov    QWORD PTR [rsi+0x80],0x0
    0x20bc5eb: ret
    */
    throw "TODO: reconstruct 0x20bc5e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::MajorPlayersAnalyzer
// XP2 pending 0x20bc5f0
void GameCore::AI::MajorPlayersAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc5f0: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bc5fa: ret
    */
    throw "TODO: reconstruct 0x20bc5f0";
}
// XP2 pending 0x20bc600
bool GameCore::AI::MajorPlayersAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc600: push   r15
    0x20bc602: push   r14
    0x20bc604: push   rbx
    0x20bc605: mov    r15,rsi
    0x20bc608: mov    rdi,QWORD PTR [r15+0x80]
    0x20bc60f: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20bc614: mov    rdi,rax
    0x20bc617: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20bc61c: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20bc621: mov    rbx,rax
    0x20bc624: mov    rdi,rbx
    0x20bc627: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x20bc62c: mov    r14,rax
    0x20bc62f: mov    rdi,rbx
    0x20bc632: call   1f089d0 <GameCore::Player::Manager::GetAliveMinors() const@plt>
    0x20bc637: mov    ebx,DWORD PTR [r15+0xd0]
    0x20bc63e: jmp    20bc651
    0x20bc640: mov    ebx,DWORD PTR [r15+0xd0]
    0x20bc647: add    ebx,0x1
    0x20bc64a: mov    DWORD PTR [r15+0xd0],ebx
    0x20bc651: mov    rdi,r14
    0x20bc654: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x20bc659: cmp    ebx,eax
    0x20bc65b: jae    20bc693
    0x20bc65d: mov    esi,DWORD PTR [r15+0xd0]
    0x20bc664: mov    rdi,r14
    0x20bc667: call   1f220a0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::operator[](unsigned int) const@plt>
    0x20bc66c: mov    rbx,QWORD PTR [rax]
    0x20bc66f: mov    rdi,rbx
    0x20bc672: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x20bc677: test   al,al
    0x20bc679: je     20bc640
    0x20bc67b: mov    rdi,rbx
    0x20bc67e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20bc683: mov    DWORD PTR [r15+0x40],eax
    0x20bc687: add    DWORD PTR [r15+0xd0],0x1
    0x20bc68f: mov    al,0x1
    0x20bc691: jmp    20bc695
    0x20bc693: xor    eax,eax
    0x20bc695: pop    rbx
    0x20bc696: pop    r14
    0x20bc698: pop    r15
    0x20bc69a: ret
    */
    throw "TODO: reconstruct 0x20bc600";
}
// XP2 pending 0x20bc6a0
void GameCore::AI::MajorPlayersAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc6a0: mov    DWORD PTR [rsi+0x40],0xffffffff
    0x20bc6a7: ret
    */
    throw "TODO: reconstruct 0x20bc6a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::MinorPlayersAnalyzer
// XP2 pending 0x20bc6b0
void GameCore::AI::MinorPlayersAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc6b0: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bc6ba: ret
    */
    throw "TODO: reconstruct 0x20bc6b0";
}
// XP2 pending 0x20bc6c0
bool GameCore::AI::MinorPlayersAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc6c0: push   r15
    0x20bc6c2: push   r14
    0x20bc6c4: push   rbx
    0x20bc6c5: mov    r15,rsi
    0x20bc6c8: mov    rdi,QWORD PTR [r15+0x80]
    0x20bc6cf: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20bc6d4: mov    rdi,rax
    0x20bc6d7: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20bc6dc: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20bc6e1: mov    rdi,rax
    0x20bc6e4: call   1f089d0 <GameCore::Player::Manager::GetAliveMinors() const@plt>
    0x20bc6e9: mov    r14,rax
    0x20bc6ec: mov    ebx,DWORD PTR [r15+0xd0]
    0x20bc6f3: jmp    20bc711
    0x20bc6f5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20bc700: mov    ebx,DWORD PTR [r15+0xd0]
    0x20bc707: add    ebx,0x1
    0x20bc70a: mov    DWORD PTR [r15+0xd0],ebx
    0x20bc711: mov    rdi,r14
    0x20bc714: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x20bc719: cmp    ebx,eax
    0x20bc71b: jae    20bc74b
    0x20bc71d: mov    esi,DWORD PTR [r15+0xd0]
    0x20bc724: mov    rdi,r14
    0x20bc727: call   1f220a0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::operator[](unsigned int) const@plt>
    0x20bc72c: mov    rbx,QWORD PTR [rax]
    0x20bc72f: mov    rdi,rbx
    0x20bc732: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x20bc737: test   al,al
    0x20bc739: je     20bc700
    0x20bc73b: mov    rdi,rbx
    0x20bc73e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20bc743: mov    DWORD PTR [r15+0x40],eax
    0x20bc747: mov    al,0x1
    0x20bc749: jmp    20bc74d
    0x20bc74b: xor    eax,eax
    0x20bc74d: pop    rbx
    0x20bc74e: pop    r14
    0x20bc750: pop    r15
    0x20bc752: ret
    */
    throw "TODO: reconstruct 0x20bc6c0";
}
// XP2 pending 0x20bc760
void GameCore::AI::MinorPlayersAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc760: mov    DWORD PTR [rsi+0x40],0xffffffff
    0x20bc767: ret
    */
    throw "TODO: reconstruct 0x20bc760";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::OwnerAnalyzer
// XP2 pending 0x20bc770
void GameCore::AI::OwnerAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc770: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bc777: ret
    */
    throw "TODO: reconstruct 0x20bc770";
}
// XP2 pending 0x20bc780
bool GameCore::AI::OwnerAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc780: cmp    BYTE PTR [rsi+0xcc],0x0
    0x20bc787: je     20bc78c
    0x20bc789: xor    eax,eax
    0x20bc78b: ret
    0x20bc78c: mov    BYTE PTR [rsi+0xcc],0x1
    0x20bc793: mov    al,0x1
    0x20bc795: ret
    */
    throw "TODO: reconstruct 0x20bc780";
}
// XP2 pending 0x20bc7a0
void GameCore::AI::OwnerAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc7a0: ret
    */
    throw "TODO: reconstruct 0x20bc7a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerCapitalCityAnalyzer
// XP2 pending 0x20bc7b0
void GameCore::AI::PlayerCapitalCityAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc7b0: mov    QWORD PTR [rsi+0x70],0x0
    0x20bc7b8: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bc7bf: ret
    */
    throw "TODO: reconstruct 0x20bc7b0";
}
// XP2 pending 0x20bc7c0
bool GameCore::AI::PlayerCapitalCityAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc7c0: push   r15
    0x20bc7c2: push   r14
    0x20bc7c4: push   rbx
    0x20bc7c5: sub    rsp,0x10
    0x20bc7c9: mov    r14,rsi
    0x20bc7cc: cmp    BYTE PTR [r14+0xcc],0x0
    0x20bc7d4: je     20bc7e2
    0x20bc7d6: xor    eax,eax
    0x20bc7d8: add    rsp,0x10
    0x20bc7dc: pop    rbx
    0x20bc7dd: pop    r14
    0x20bc7df: pop    r15
    0x20bc7e1: ret
    0x20bc7e2: mov    rdi,QWORD PTR [r14+0x80]
    0x20bc7e9: test   rdi,rdi
    0x20bc7ec: je     20bc7d6
    0x20bc7ee: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20bc7f3: mov    rdi,rax
    0x20bc7f6: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x20bc7fb: mov    QWORD PTR [rsp+0x8],rax
    0x20bc800: mov    rdi,QWORD PTR [r14+0x80]
    0x20bc807: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20bc80c: mov    rdi,rax
    0x20bc80f: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x20bc814: mov    QWORD PTR [rsp],rax
    0x20bc818: lea    rdi,[rsp+0x8]
    0x20bc81d: mov    rsi,rsp
    0x20bc820: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20bc825: test   al,al
    0x20bc827: je     20bc7d6
    0x20bc829: lea    rbx,[rsp+0x8]
    0x20bc82e: mov    r15,rsp
    0x20bc831: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20bc840: mov    rdi,rbx
    0x20bc843: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x20bc848: mov    rdi,rax
    0x20bc84b: call   1ef4ec0 <GameCore::City::Instance::IsCapital() const@plt>
    0x20bc850: test   al,al
    0x20bc852: jne    20bc888
    0x20bc854: mov    rdi,rbx
    0x20bc857: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20bc85c: mov    rdi,QWORD PTR [r14+0x80]
    0x20bc863: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20bc868: mov    rdi,rax
    0x20bc86b: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x20bc870: mov    QWORD PTR [rsp],rax
    0x20bc874: mov    rdi,rbx
    0x20bc877: mov    rsi,r15
    0x20bc87a: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20bc87f: test   al,al
    0x20bc881: jne    20bc840
    0x20bc883: jmp    20bc7d6
    0x20bc888: lea    rdi,[rsp+0x8]
    0x20bc88d: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20bc892: mov    QWORD PTR [r14+0x70],rax
    0x20bc896: mov    BYTE PTR [r14+0xcc],0x1
    0x20bc89e: mov    al,0x1
    0x20bc8a0: jmp    20bc7d8
    */
    throw "TODO: reconstruct 0x20bc7c0";
}
// XP2 pending 0x20bc8b0
void GameCore::AI::PlayerCapitalCityAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc8b0: mov    QWORD PTR [rsi+0x70],0x0
    0x20bc8b8: ret
    */
    throw "TODO: reconstruct 0x20bc8b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerCapitalDistrictsAnalyzer
// XP2 pending 0x20bc8c0
void GameCore::AI::PlayerCapitalDistrictsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc8c0: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bc8ca: ret
    */
    throw "TODO: reconstruct 0x20bc8c0";
}
// XP2 pending 0x20bc8d0
bool GameCore::AI::PlayerCapitalDistrictsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc8d0: push   r15
    0x20bc8d2: push   r14
    0x20bc8d4: push   r13
    0x20bc8d6: push   r12
    0x20bc8d8: push   rbx
    0x20bc8d9: sub    rsp,0x20
    0x20bc8dd: mov    r13,rsi
    0x20bc8e0: mov    rdi,QWORD PTR [r13+0x80]
    0x20bc8e7: test   rdi,rdi
    0x20bc8ea: je     20bca0c
    0x20bc8f0: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20bc8f5: mov    rdi,rax
    0x20bc8f8: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x20bc8fd: mov    QWORD PTR [rsp],rax
    0x20bc901: mov    rdi,QWORD PTR [r13+0x80]
    0x20bc908: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20bc90d: mov    rdi,rax
    0x20bc910: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x20bc915: mov    QWORD PTR [rsp+0x8],rax
    0x20bc91a: mov    rdi,rsp
    0x20bc91d: lea    rsi,[rsp+0x8]
    0x20bc922: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20bc927: test   al,al
    0x20bc929: je     20bca0c
    0x20bc92f: mov    r14,rsp
    0x20bc932: lea    r15,[rsp+0x8]
    0x20bc937: nop    WORD PTR [rax+rax*1+0x0]
    0x20bc940: mov    rdi,r14
    0x20bc943: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x20bc948: mov    rdi,rax
    0x20bc94b: call   1ef4ec0 <GameCore::City::Instance::IsCapital() const@plt>
    0x20bc950: test   al,al
    0x20bc952: je     20bc9d8
    0x20bc958: mov    rdi,r14
    0x20bc95b: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x20bc960: mov    rdi,rax
    0x20bc963: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20bc968: mov    r12,rax
    0x20bc96b: mov    rdi,r12
    0x20bc96e: call   1e69580 <GameCore::City::Districts::GetList() const@plt>
    0x20bc973: mov    rdi,r15
    0x20bc976: mov    rsi,rax
    0x20bc979: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x20bc97e: xchg   ax,ax
    0x20bc980: mov    ebx,DWORD PTR [r13+0xd0]
    0x20bc987: mov    rdi,r15
    0x20bc98a: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20bc98f: cmp    ebx,eax
    0x20bc991: jae    20bc9d0
    0x20bc993: movsxd rsi,DWORD PTR [r13+0xd0]
    0x20bc99a: lea    eax,[rsi+0x1]
    0x20bc99d: mov    DWORD PTR [r13+0xd0],eax
    0x20bc9a4: mov    rdi,r15
    0x20bc9a7: call   1f2b4b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20bc9ac: mov    esi,DWORD PTR [rax]
    0x20bc9ae: mov    rdi,r12
    0x20bc9b1: call   1f03be0 <GameCore::City::Districts::GetDistrictByID(unsigned int) const@plt>
    0x20bc9b6: mov    rbx,rax
    0x20bc9b9: mov    rdi,rbx
    0x20bc9bc: call   1e78370 <GameCore::District::Instance::IsMarkedForDelete() const@plt>
    0x20bc9c1: test   al,al
    0x20bc9c3: jne    20bc980
    0x20bc9c5: jmp    20bca1c
    0x20bc9c7: nop    WORD PTR [rax+rax*1+0x0]
    0x20bc9d0: mov    rdi,r15
    0x20bc9d3: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20bc9d8: mov    rdi,r14
    0x20bc9db: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20bc9e0: mov    rdi,QWORD PTR [r13+0x80]
    0x20bc9e7: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20bc9ec: mov    rdi,rax
    0x20bc9ef: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x20bc9f4: mov    QWORD PTR [rsp+0x8],rax
    0x20bc9f9: mov    rdi,r14
    0x20bc9fc: mov    rsi,r15
    0x20bc9ff: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20bca04: test   al,al
    0x20bca06: jne    20bc940
    0x20bca0c: xor    eax,eax
    0x20bca0e: add    rsp,0x20
    0x20bca12: pop    rbx
    0x20bca13: pop    r12
    0x20bca15: pop    r13
    0x20bca17: pop    r14
    0x20bca19: pop    r15
    0x20bca1b: ret
    0x20bca1c: mov    QWORD PTR [r13+0x78],rbx
    0x20bca20: lea    rdi,[rsp+0x8]
    0x20bca25: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20bca2a: mov    al,0x1
    0x20bca2c: jmp    20bca0e
    0x20bca2e: mov    rbx,rax
    0x20bca31: lea    rdi,[rsp+0x8]
    0x20bca36: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20bca3b: mov    rdi,rbx
    0x20bca3e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20bc8d0";
}
// XP2 pending 0x20bca50
void GameCore::AI::PlayerCapitalDistrictsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bca50: mov    QWORD PTR [rsi+0x78],0x0
    0x20bca58: ret
    */
    throw "TODO: reconstruct 0x20bca50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerCitiesAnalyzer
// XP2 pending 0x20bca60
void GameCore::AI::PlayerCitiesAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bca60: mov    QWORD PTR [rsi+0x70],0x0
    0x20bca68: cmp    QWORD PTR [rsi+0x80],0x0
    0x20bca70: je     20bca7d
    0x20bca72: mov    QWORD PTR [rsi+0xd0],0x0
    0x20bca7d: ret
    */
    throw "TODO: reconstruct 0x20bca60";
}
// XP2 pending 0x20bca80
bool GameCore::AI::PlayerCitiesAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bca80: push   rbp
    0x20bca81: push   rbx
    0x20bca82: push   rax
    0x20bca83: mov    rbx,rsi
    0x20bca86: cmp    QWORD PTR [rbx+0x80],0x0
    0x20bca8e: je     20bcb2f
    0x20bca94: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20bcaa0: mov    ebp,DWORD PTR [rbx+0xd0]
    0x20bcaa6: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bcaad: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20bcab2: mov    rdi,rax
    0x20bcab5: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x20bcaba: mov    rdi,rax
    0x20bcabd: call   1e36d80 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::GetLastIndex() const@plt>
    0x20bcac2: cmp    ebp,eax
    0x20bcac4: jg     20bcb0f
    0x20bcac6: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bcacd: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20bcad2: mov    rdi,rax
    0x20bcad5: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x20bcada: mov    esi,DWORD PTR [rbx+0xd0]
    0x20bcae0: lea    ecx,[rsi+0x1]
    0x20bcae3: mov    DWORD PTR [rbx+0xd0],ecx
    0x20bcae9: mov    rdi,rax
    0x20bcaec: call   1e8c0b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::GetAtIndex(int) const@plt>
    0x20bcaf1: mov    QWORD PTR [rbx+0x70],rax
    0x20bcaf5: test   rax,rax
    0x20bcaf8: je     20bcaa0
    0x20bcafa: mov    rdi,rax
    0x20bcafd: call   1f5df80 <GameCore::City::CInstance::IsDelayedDeath() const@plt>
    0x20bcb02: test   al,al
    0x20bcb04: jne    20bcaa0
    0x20bcb06: add    DWORD PTR [rbx+0xd4],0x1
    0x20bcb0d: jmp    20bcb2b
    0x20bcb0f: mov    eax,DWORD PTR [rbx+0xd4]
    0x20bcb15: lea    ecx,[rax+0x1]
    0x20bcb18: mov    DWORD PTR [rbx+0xd4],ecx
    0x20bcb1e: cmp    eax,0x4
    0x20bcb21: jg     20bcb2f
    0x20bcb23: mov    QWORD PTR [rbx+0x70],0x0
    0x20bcb2b: mov    al,0x1
    0x20bcb2d: jmp    20bcb31
    0x20bcb2f: xor    eax,eax
    0x20bcb31: add    rsp,0x8
    0x20bcb35: pop    rbx
    0x20bcb36: pop    rbp
    0x20bcb37: ret
    */
    throw "TODO: reconstruct 0x20bca80";
}
// XP2 pending 0x20bcb40
void GameCore::AI::PlayerCitiesAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcb40: mov    QWORD PTR [rsi+0x70],0x0
    0x20bcb48: ret
    */
    throw "TODO: reconstruct 0x20bcb40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerDistrictsAnalyzer
// XP2 pending 0x20bcb50
void GameCore::AI::PlayerDistrictsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcb50: mov    QWORD PTR [rsi+0x78],0x0
    0x20bcb58: cmp    QWORD PTR [rsi+0x80],0x0
    0x20bcb60: je     20bcb6d
    0x20bcb62: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bcb6c: ret
    0x20bcb6d: cmp    DWORD PTR [rsi+0x1c],0xffffffff
    0x20bcb71: je     20bcb84
    0x20bcb73: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bcb7d: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bcb84: ret
    */
    throw "TODO: reconstruct 0x20bcb50";
}
// XP2 pending 0x20bcb90
bool GameCore::AI::PlayerDistrictsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcb90: push   rbp
    0x20bcb91: push   rbx
    0x20bcb92: push   rax
    0x20bcb93: mov    rbx,rsi
    0x20bcb96: cmp    QWORD PTR [rbx+0x80],0x0
    0x20bcb9e: je     20bcc2c
    0x20bcba4: mov    ebp,DWORD PTR [rbx+0xd0]
    0x20bcbaa: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bcbb1: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x20bcbb6: mov    rdi,rax
    0x20bcbb9: call   1f94e90 <GameCore::Player::Districts::GetList() const@plt>
    0x20bcbbe: mov    rdi,rax
    0x20bcbc1: call   1e1acb0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::GetLastIndex() const@plt>
    0x20bcbc6: cmp    ebp,eax
    0x20bcbc8: jg     20bcc3b
    0x20bcbca: nop    WORD PTR [rax+rax*1+0x0]
    0x20bcbd0: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bcbd7: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x20bcbdc: mov    rdi,rax
    0x20bcbdf: call   1f94e90 <GameCore::Player::Districts::GetList() const@plt>
    0x20bcbe4: mov    esi,DWORD PTR [rbx+0xd0]
    0x20bcbea: lea    ecx,[rsi+0x1]
    0x20bcbed: mov    DWORD PTR [rbx+0xd0],ecx
    0x20bcbf3: mov    rdi,rax
    0x20bcbf6: call   1e06200 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::GetAtIndex(int) const@plt>
    0x20bcbfb: mov    QWORD PTR [rbx+0x78],rax
    0x20bcbff: test   rax,rax
    0x20bcc02: jne    20bcc46
    0x20bcc04: mov    ebp,DWORD PTR [rbx+0xd0]
    0x20bcc0a: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bcc11: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x20bcc16: mov    rdi,rax
    0x20bcc19: call   1f94e90 <GameCore::Player::Districts::GetList() const@plt>
    0x20bcc1e: mov    rdi,rax
    0x20bcc21: call   1e1acb0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::GetLastIndex() const@plt>
    0x20bcc26: cmp    ebp,eax
    0x20bcc28: jle    20bcbd0
    0x20bcc2a: jmp    20bcc3b
    0x20bcc2c: cmp    DWORD PTR [rbx+0x1c],0xffffffff
    0x20bcc30: je     20bcc3b
    0x20bcc32: cmp    BYTE PTR [rbx+0xcc],0x0
    0x20bcc39: je     20bcc3f
    0x20bcc3b: xor    eax,eax
    0x20bcc3d: jmp    20bcc48
    0x20bcc3f: mov    BYTE PTR [rbx+0xcc],0x1
    0x20bcc46: mov    al,0x1
    0x20bcc48: add    rsp,0x8
    0x20bcc4c: pop    rbx
    0x20bcc4d: pop    rbp
    0x20bcc4e: ret
    */
    throw "TODO: reconstruct 0x20bcb90";
}
// XP2 pending 0x20bcc50
void GameCore::AI::PlayerDistrictsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcc50: mov    QWORD PTR [rsi+0x78],0x0
    0x20bcc58: ret
    */
    throw "TODO: reconstruct 0x20bcc50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerPlotYieldsAnalyzer
// XP2 pending 0x20bcc60
void GameCore::AI::PlayerPlotYieldsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcc60: cmp    QWORD PTR [rsi+0x88],0x0
    0x20bcc68: je     20bcc74
    0x20bcc6a: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bcc74: ret
    */
    throw "TODO: reconstruct 0x20bcc60";
}
// XP2 pending 0x20bcc80
bool GameCore::AI::PlayerPlotYieldsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcc80: cmp    QWORD PTR [rsi+0x88],0x0
    0x20bcc88: je     20bcc96
    0x20bcc8a: cmp    DWORD PTR [rsi+0xd0],0x0
    0x20bcc91: jle    20bcc99
    0x20bcc93: xor    eax,eax
    0x20bcc95: ret
    0x20bcc96: xor    eax,eax
    0x20bcc98: ret
    0x20bcc99: mov    DWORD PTR [rsi+0xd0],0x1
    0x20bcca3: mov    al,0x1
    0x20bcca5: ret
    */
    throw "TODO: reconstruct 0x20bcc80";
}
// XP2 pending 0x20bccb0
void GameCore::AI::PlayerPlotYieldsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bccb0: ret
    */
    throw "TODO: reconstruct 0x20bccb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerUnitsAnalyzer
// XP2 pending 0x20bccc0
void GameCore::AI::PlayerUnitsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bccc0: mov    QWORD PTR [rsi+0x90],0x0
    0x20bcccb: cmp    QWORD PTR [rsi+0x80],0x0
    0x20bccd3: je     20bccdf
    0x20bccd5: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bccdf: ret
    */
    throw "TODO: reconstruct 0x20bccc0";
}
// XP2 pending 0x20bcce0
bool GameCore::AI::PlayerUnitsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcce0: push   rbp
    0x20bcce1: push   rbx
    0x20bcce2: push   rax
    0x20bcce3: mov    rbx,rsi
    0x20bcce6: cmp    QWORD PTR [rbx+0x80],0x0
    0x20bccee: je     20bcd5d
    0x20bccf0: mov    ebp,DWORD PTR [rbx+0xd0]
    0x20bccf6: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bccfd: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20bcd02: mov    rdi,rax
    0x20bcd05: call   1f34760 <GameCore::Player::Units::GetList() const@plt>
    0x20bcd0a: mov    rdi,rax
    0x20bcd0d: call   1f8d030 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::GetLastIndex() const@plt>
    0x20bcd12: cmp    ebp,eax
    0x20bcd14: jg     20bcd5d
    0x20bcd16: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bcd1d: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20bcd22: mov    rdi,rax
    0x20bcd25: call   1f34760 <GameCore::Player::Units::GetList() const@plt>
    0x20bcd2a: mov    esi,DWORD PTR [rbx+0xd0]
    0x20bcd30: lea    ecx,[rsi+0x1]
    0x20bcd33: mov    DWORD PTR [rbx+0xd0],ecx
    0x20bcd39: mov    rdi,rax
    0x20bcd3c: call   1e543c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::GetAtIndex(int) const@plt>
    0x20bcd41: mov    QWORD PTR [rbx+0x90],rax
    0x20bcd48: test   rax,rax
    0x20bcd4b: je     20bccf0
    0x20bcd4d: mov    rdi,rax
    0x20bcd50: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x20bcd55: test   al,al
    0x20bcd57: jne    20bccf0
    0x20bcd59: mov    al,0x1
    0x20bcd5b: jmp    20bcd5f
    0x20bcd5d: xor    eax,eax
    0x20bcd5f: add    rsp,0x8
    0x20bcd63: pop    rbx
    0x20bcd64: pop    rbp
    0x20bcd65: ret
    */
    throw "TODO: reconstruct 0x20bcce0";
}
// XP2 pending 0x20bcd70
void GameCore::AI::PlayerUnitsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcd70: mov    QWORD PTR [rsi+0x90],0x0
    0x20bcd7b: ret
    */
    throw "TODO: reconstruct 0x20bcd70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::SinglePlotYieldsAnalyzer
// XP2 pending 0x20bcd80
void GameCore::AI::SinglePlotYieldsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcd80: cmp    QWORD PTR [rsi+0x88],0x0
    0x20bcd88: je     20bcd94
    0x20bcd8a: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bcd94: ret
    */
    throw "TODO: reconstruct 0x20bcd80";
}
// XP2 pending 0x20bcda0
bool GameCore::AI::SinglePlotYieldsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcda0: cmp    QWORD PTR [rsi+0x88],0x0
    0x20bcda8: je     20bcdb6
    0x20bcdaa: cmp    DWORD PTR [rsi+0xd0],0x0
    0x20bcdb1: jle    20bcdb9
    0x20bcdb3: xor    eax,eax
    0x20bcdb5: ret
    0x20bcdb6: xor    eax,eax
    0x20bcdb8: ret
    0x20bcdb9: mov    DWORD PTR [rsi+0xd0],0x1
    0x20bcdc3: mov    al,0x1
    0x20bcdc5: ret
    */
    throw "TODO: reconstruct 0x20bcda0";
}
// XP2 pending 0x20bcdd0
void GameCore::AI::SinglePlotYieldsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcdd0: ret
    */
    throw "TODO: reconstruct 0x20bcdd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::UnitCombatAnalyzer
// XP2 pending 0x20bcde0
void GameCore::AI::UnitCombatAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcde0: push   rbx
    0x20bcde1: mov    rbx,rsi
    0x20bcde4: cmp    QWORD PTR [rbx+0x80],0x0
    0x20bcdec: jne    20bce0d
    0x20bcdee: mov    rdi,QWORD PTR [rbx+0x90]
    0x20bcdf5: test   rdi,rdi
    0x20bcdf8: je     20bce0d
    0x20bcdfa: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x20bcdff: mov    edi,eax
    0x20bce01: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20bce06: mov    QWORD PTR [rbx+0x80],rax
    0x20bce0d: mov    DWORD PTR [rbx+0xd0],0xffffffff
    0x20bce17: pop    rbx
    0x20bce18: ret
    */
    throw "TODO: reconstruct 0x20bcde0";
}
// XP2 pending 0x20bce20
bool GameCore::AI::UnitCombatAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bce20: push   rbp
    0x20bce21: push   r14
    0x20bce23: push   rbx
    0x20bce24: mov    rbx,rsi
    0x20bce27: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bce2e: test   rdi,rdi
    0x20bce31: je     20bcea2
    0x20bce33: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20bce38: mov    rdi,rax
    0x20bce3b: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20bce40: mov    r14,rax
    0x20bce43: mov    ebp,DWORD PTR [rbx+0xd0]
    0x20bce49: add    ebp,0x1
    0x20bce4c: mov    DWORD PTR [rbx+0xd0],ebp
    0x20bce52: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20bce57: mov    rdi,rax
    0x20bce5a: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x20bce5f: cmp    ebp,eax
    0x20bce61: jge    20bcea2
    0x20bce63: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20bce70: mov    esi,DWORD PTR [rbx+0xd0]
    0x20bce76: mov    rdi,r14
    0x20bce79: call   1f57bf0 <GameCore::AI::CivKnowledge::GetTotalHostileArmiesOfType(GameCore::UnitTypes) const@plt>
    0x20bce7e: mov    ebp,DWORD PTR [rbx+0xd0]
    0x20bce84: test   eax,eax
    0x20bce86: jne    20bcea9
    0x20bce88: add    ebp,0x1
    0x20bce8b: mov    DWORD PTR [rbx+0xd0],ebp
    0x20bce91: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20bce96: mov    rdi,rax
    0x20bce99: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x20bce9e: cmp    ebp,eax
    0x20bcea0: jl     20bce70
    0x20bcea2: xor    eax,eax
    0x20bcea4: pop    rbx
    0x20bcea5: pop    r14
    0x20bcea7: pop    rbp
    0x20bcea8: ret
    0x20bcea9: mov    DWORD PTR [rbx+0x5c],ebp
    0x20bceac: mov    DWORD PTR [rbx+0x8],eax
    0x20bceaf: mov    al,0x1
    0x20bceb1: jmp    20bcea4
    */
    throw "TODO: reconstruct 0x20bce20";
}
// XP2 pending 0x20bcec0
void GameCore::AI::UnitCombatAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcec0: mov    DWORD PTR [rsi+0x5c],0xffffffff
    0x20bcec7: mov    DWORD PTR [rsi+0x8],0x0
    0x20bcece: ret
    */
    throw "TODO: reconstruct 0x20bcec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::UnitNearestCityAnalyzer
// XP2 pending 0x20bced0
void GameCore::AI::UnitNearestCityAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bced0: cmp    QWORD PTR [rsi+0x90],0x0
    0x20bced8: je     20bcee4
    0x20bceda: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bcee4: ret
    */
    throw "TODO: reconstruct 0x20bced0";
}
// XP2 pending 0x20bcef0
bool GameCore::AI::UnitNearestCityAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcef0: push   r15
    0x20bcef2: push   r14
    0x20bcef4: push   rbx
    0x20bcef5: mov    rbx,rsi
    0x20bcef8: mov    rdi,QWORD PTR [rbx+0x90]
    0x20bceff: test   rdi,rdi
    0x20bcf02: je     20bcf0d
    0x20bcf04: cmp    DWORD PTR [rbx+0xd0],0x0
    0x20bcf0b: jle    20bcf11
    0x20bcf0d: xor    eax,eax
    0x20bcf0f: jmp    20bcf65
    0x20bcf11: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x20bcf16: mov    edi,eax
    0x20bcf18: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20bcf1d: mov    rdi,rax
    0x20bcf20: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20bcf25: mov    r14,rax
    0x20bcf28: mov    rdi,QWORD PTR [rbx+0x90]
    0x20bcf2f: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x20bcf34: mov    r15,rax
    0x20bcf37: mov    rdi,QWORD PTR [rbx+0x90]
    0x20bcf3e: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x20bcf43: mov    edx,0x1
    0x20bcf48: mov    rdi,r14
    0x20bcf4b: mov    rsi,r15
    0x20bcf4e: mov    ecx,eax
    0x20bcf50: call   1ea3d40 <GameCore::Player::Cities::FindClosest(GameCore::Map::Plot::Instance const*, bool, GameCore::PlayerTypes) const@plt>
    0x20bcf55: mov    QWORD PTR [rbx+0x70],rax
    0x20bcf59: mov    DWORD PTR [rbx+0xd0],0x1
    0x20bcf63: mov    al,0x1
    0x20bcf65: pop    rbx
    0x20bcf66: pop    r14
    0x20bcf68: pop    r15
    0x20bcf6a: ret
    */
    throw "TODO: reconstruct 0x20bcef0";
}
// XP2 pending 0x20bcf70
void GameCore::AI::UnitNearestCityAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcf70: mov    QWORD PTR [rsi+0x70],0x0
    0x20bcf78: ret
    */
    throw "TODO: reconstruct 0x20bcf70";
}
#endif // XP2 scaffold
