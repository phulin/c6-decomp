
#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::Blackboard
// XP2 pending 0x26e71f0
GameCore::AI::BehaviorTree::Blackboard & GameCore::AI::BehaviorTree::Blackboard::operator=(const GameCore::AI::BehaviorTree::Blackboard &) {
    /* XP2 assembly
    0x26e71f0: push   r14
    0x26e71f2: push   rbx
    0x26e71f3: push   rax
    0x26e71f4: mov    rbx,rsi
    0x26e71f7: mov    r14,rdi
    0x26e71fa: call   1e715d0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::operator=(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26e71ff: lea    rdi,[r14+0x20]
    0x26e7203: lea    rsi,[rbx+0x20]
    0x26e7207: call   1ece030 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::operator=(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26e720c: lea    rdi,[r14+0x40]
    0x26e7210: lea    rsi,[rbx+0x40]
    0x26e7214: call   1e0d440 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::operator=(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26e7219: lea    rdi,[r14+0x60]
    0x26e721d: lea    rsi,[rbx+0x60]
    0x26e7221: call   1fb41a0 <GameCore::AI::BehaviorTree::BlackboardVector<int>::operator=(GameCore::AI::BehaviorTree::BlackboardVector<int> const&)@plt>
    0x26e7226: mov    rdi,r14
    0x26e7229: sub    rdi,0xffffffffffffff80
    0x26e722d: mov    rsi,rbx
    0x26e7230: sub    rsi,0xffffffffffffff80
    0x26e7234: call   1ede290 <GameCore::AI::BehaviorTree::BlackboardVector<bool>::operator=(GameCore::AI::BehaviorTree::BlackboardVector<bool> const&)@plt>
    0x26e7239: lea    rdi,[r14+0xa0]
    0x26e7240: lea    rsi,[rbx+0xa0]
    0x26e7247: call   1f8eb40 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::operator=(GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord> const&)@plt>
    0x26e724c: lea    rdi,[r14+0xc0]
    0x26e7253: lea    rsi,[rbx+0xc0]
    0x26e725a: call   1f1af00 <GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> > const&)@plt>
    0x26e725f: lea    rdi,[r14+0xe0]
    0x26e7266: lea    rsi,[rbx+0xe0]
    0x26e726d: call   1e8e040 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::operator=(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26e7272: lea    rdi,[r14+0x100]
    0x26e7279: lea    rsi,[rbx+0x100]
    0x26e7280: call   1fb2480 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::operator=(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26e7285: lea    rdi,[r14+0x120]
    0x26e728c: lea    rsi,[rbx+0x120]
    0x26e7293: call   1f222b0 <GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> >::operator=(GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> > const&)@plt>
    0x26e7298: lea    rdi,[r14+0x140]
    0x26e729f: lea    rsi,[rbx+0x140]
    0x26e72a6: call   1e1fae0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::operator=(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26e72ab: lea    rdi,[r14+0x160]
    0x26e72b2: lea    rsi,[rbx+0x160]
    0x26e72b9: call   1edfd80 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::operator=(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26e72be: movups xmm0,XMMWORD PTR [rbx+0x180]
    0x26e72c5: movups xmm1,XMMWORD PTR [rbx+0x190]
    0x26e72cc: movups xmm2,XMMWORD PTR [rbx+0x1a0]
    0x26e72d3: movups xmm3,XMMWORD PTR [rbx+0x1b0]
    0x26e72da: movups XMMWORD PTR [r14+0x180],xmm0
    0x26e72e2: movups XMMWORD PTR [r14+0x190],xmm1
    0x26e72ea: movups XMMWORD PTR [r14+0x1a0],xmm2
    0x26e72f2: movups XMMWORD PTR [r14+0x1b0],xmm3
    0x26e72fa: movups xmm0,XMMWORD PTR [rbx+0x1c0]
    0x26e7301: movups XMMWORD PTR [r14+0x1c0],xmm0
    0x26e7309: movups xmm0,XMMWORD PTR [rbx+0x1d0]
    0x26e7310: movups XMMWORD PTR [r14+0x1d0],xmm0
    0x26e7318: mov    eax,DWORD PTR [rbx+0x1e0]
    0x26e731e: mov    DWORD PTR [r14+0x1e0],eax
    0x26e7325: lea    rdi,[r14+0x1e8]
    0x26e732c: lea    rsi,[rbx+0x1e8]
    0x26e7333: call   1f9f490 <Types::Vector<GameCore::AI::BehaviorTree::Blackboard::JobHolder, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::Blackboard::JobHolder, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e7338: lea    rdi,[r14+0x200]
    0x26e733f: add    rbx,0x200
    0x26e7346: mov    rsi,rbx
    0x26e7349: call   1ed93e0 <GameCore::AI::BehaviorTree::StringTable::operator=(GameCore::AI::BehaviorTree::StringTable const&)@plt>
    0x26e734e: mov    rax,r14
    0x26e7351: add    rsp,0x8
    0x26e7355: pop    rbx
    0x26e7356: pop    r14
    0x26e7358: ret
    */
    throw "TODO: reconstruct 0x26e71f0";
}
// XP2 pending 0x26c4460
GameCore::AI::BehaviorTree::Blackboard::Blackboard() {
    /* XP2 assembly
    0x26c4460: push   rbp
    0x26c4461: push   r15
    0x26c4463: push   r14
    0x26c4465: push   r13
    0x26c4467: push   r12
    0x26c4469: push   rbx
    0x26c446a: sub    rsp,0x48
    0x26c446e: mov    rbx,rdi
    0x26c4471: call   1e56130 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::BlackboardVector()@plt>
    0x26c4476: lea    r14,[rbx+0x20]
    0x26c447a: mov    rdi,r14
    0x26c447d: call   1f19c10 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::BlackboardVector()@plt>
    0x26c4482: lea    r12,[rbx+0x40]
    0x26c4486: mov    rdi,r12
    0x26c4489: mov    QWORD PTR [rsp+0x40],r14
    0x26c448e: call   1ef8450 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::BlackboardVector()@plt>
    0x26c4493: lea    r15,[rbx+0x60]
    0x26c4497: mov    rdi,r15
    0x26c449a: mov    QWORD PTR [rsp+0x38],r12
    0x26c449f: call   1e2a720 <GameCore::AI::BehaviorTree::BlackboardVector<int>::BlackboardVector()@plt>
    0x26c44a4: mov    rbp,rbx
    0x26c44a7: sub    rbp,0xffffffffffffff80
    0x26c44ab: mov    rdi,rbp
    0x26c44ae: mov    QWORD PTR [rsp+0x30],r15
    0x26c44b3: call   1ef6cc0 <GameCore::AI::BehaviorTree::BlackboardVector<bool>::BlackboardVector()@plt>
    0x26c44b8: lea    r13,[rbx+0xa0]
    0x26c44bf: mov    rdi,r13
    0x26c44c2: mov    QWORD PTR [rsp+0x28],rbp
    0x26c44c7: call   1f9f9f0 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::BlackboardVector()@plt>
    0x26c44cc: lea    rdi,[rbx+0xc0]
    0x26c44d3: mov    QWORD PTR [rsp+0x18],rdi
    0x26c44d8: mov    QWORD PTR [rsp+0x20],r13
    0x26c44dd: call   1f22470 <GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::BlackboardVector()@plt>
    0x26c44e2: lea    rdi,[rbx+0xe0]
    0x26c44e9: mov    QWORD PTR [rsp+0x10],rdi
    0x26c44ee: call   1e975d0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::BlackboardVector()@plt>
    0x26c44f3: lea    rdi,[rbx+0x100]
    0x26c44fa: mov    QWORD PTR [rsp+0x8],rdi
    0x26c44ff: call   1f22800 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::BlackboardVector()@plt>
    0x26c4504: lea    rbp,[rbx+0x120]
    0x26c450b: mov    rdi,rbp
    0x26c450e: call   1ef69b0 <GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> >::BlackboardVector()@plt>
    0x26c4513: lea    r14,[rbx+0x140]
    0x26c451a: mov    rdi,r14
    0x26c451d: call   1f157f0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::BlackboardVector()@plt>
    0x26c4522: lea    r15,[rbx+0x160]
    0x26c4529: mov    rdi,r15
    0x26c452c: call   1e6edc0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::BlackboardVector()@plt>
    0x26c4531: mov    DWORD PTR [rbx+0x1e0],0x1
    0x26c453b: lea    r12,[rbx+0x1e8]
    0x26c4542: mov    rdi,r12
    0x26c4545: call   1f4a860 <Types::Vector<GameCore::AI::BehaviorTree::Blackboard::JobHolder, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c454a: lea    rdi,[rbx+0x200]
    0x26c4551: call   1f42720 <GameCore::AI::BehaviorTree::StringTable::StringTable()@plt>
    0x26c4556: mov    QWORD PTR [rbx+0x180],rbx
    0x26c455d: mov    rax,QWORD PTR [rsp+0x40]
    0x26c4562: mov    QWORD PTR [rbx+0x188],rax
    0x26c4569: mov    rax,QWORD PTR [rsp+0x38]
    0x26c456e: mov    QWORD PTR [rbx+0x190],rax
    0x26c4575: mov    rax,QWORD PTR [rsp+0x30]
    0x26c457a: mov    QWORD PTR [rbx+0x198],rax
    0x26c4581: mov    rax,QWORD PTR [rsp+0x28]
    0x26c4586: mov    QWORD PTR [rbx+0x1a0],rax
    0x26c458d: mov    rax,QWORD PTR [rsp+0x20]
    0x26c4592: mov    QWORD PTR [rbx+0x1a8],rax
    0x26c4599: mov    rax,QWORD PTR [rsp+0x18]
    0x26c459e: mov    QWORD PTR [rbx+0x1b0],rax
    0x26c45a5: mov    rax,QWORD PTR [rsp+0x10]
    0x26c45aa: mov    QWORD PTR [rbx+0x1b8],rax
    0x26c45b1: mov    rax,QWORD PTR [rsp+0x8]
    0x26c45b6: mov    QWORD PTR [rbx+0x1c0],rax
    0x26c45bd: mov    QWORD PTR [rbx+0x1c8],rbp
    0x26c45c4: mov    QWORD PTR [rbx+0x1d0],r14
    0x26c45cb: mov    QWORD PTR [rbx+0x1d8],r15
    0x26c45d2: add    rsp,0x48
    0x26c45d6: pop    rbx
    0x26c45d7: pop    r12
    0x26c45d9: pop    r13
    0x26c45db: pop    r14
    0x26c45dd: pop    r15
    0x26c45df: pop    rbp
    0x26c45e0: ret
    0x26c45e1: mov    r13,rax
    0x26c45e4: mov    rdi,r12
    0x26c45e7: call   1fa3240 <Types::Vector<GameCore::AI::BehaviorTree::Blackboard::JobHolder, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c45ec: jmp    26c45f1
    0x26c45ee: mov    r13,rax
    0x26c45f1: mov    rdi,r15
    0x26c45f4: call   1edb400 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::~BlackboardVector()@plt>
    0x26c45f9: jmp    26c45fe
    0x26c45fb: mov    r13,rax
    0x26c45fe: mov    rdi,r14
    0x26c4601: call   1e58030 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::~BlackboardVector()@plt>
    0x26c4606: jmp    26c460b
    0x26c4608: mov    r13,rax
    0x26c460b: mov    rdi,rbp
    0x26c460e: call   1e45e90 <GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> >::~BlackboardVector()@plt>
    0x26c4613: jmp    26c4618
    0x26c4615: mov    r13,rax
    0x26c4618: mov    rdi,QWORD PTR [rsp+0x8]
    0x26c461d: call   1f44dc0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::~BlackboardVector()@plt>
    0x26c4622: mov    rdi,QWORD PTR [rsp+0x10]
    0x26c4627: call   1f33350 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::~BlackboardVector()@plt>
    0x26c462c: mov    rdi,QWORD PTR [rsp+0x18]
    0x26c4631: call   1f84940 <GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~BlackboardVector()@plt>
    0x26c4636: mov    rdi,QWORD PTR [rsp+0x20]
    0x26c463b: call   1e94890 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::~BlackboardVector()@plt>
    0x26c4640: mov    rdi,QWORD PTR [rsp+0x28]
    0x26c4645: call   1e673d0 <GameCore::AI::BehaviorTree::BlackboardVector<bool>::~BlackboardVector()@plt>
    0x26c464a: mov    rdi,QWORD PTR [rsp+0x30]
    0x26c464f: call   1eed290 <GameCore::AI::BehaviorTree::BlackboardVector<int>::~BlackboardVector()@plt>
    0x26c4654: mov    rdi,QWORD PTR [rsp+0x38]
    0x26c4659: call   1e65490 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::~BlackboardVector()@plt>
    0x26c465e: mov    rdi,QWORD PTR [rsp+0x40]
    0x26c4663: call   1e20c40 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::~BlackboardVector()@plt>
    0x26c4668: mov    rdi,rbx
    0x26c466b: call   1f7c2a0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::~BlackboardVector()@plt>
    0x26c4670: mov    rdi,r13
    0x26c4673: call   1f76d40 <_Unwind_Resume@plt>
    0x26c4678: mov    r13,rax
    0x26c467b: jmp    26c4622
    0x26c467d: mov    r13,rax
    0x26c4680: jmp    26c462c
    0x26c4682: mov    r13,rax
    0x26c4685: jmp    26c4636
    0x26c4687: mov    r13,rax
    0x26c468a: jmp    26c4640
    0x26c468c: mov    r13,rax
    0x26c468f: jmp    26c464a
    0x26c4691: mov    r13,rax
    0x26c4694: jmp    26c4654
    0x26c4696: mov    r13,rax
    0x26c4699: jmp    26c465e
    0x26c469b: mov    r13,rax
    0x26c469e: jmp    26c4668
    */
    throw "TODO: reconstruct 0x26c4460";
}
// XP2 pending 0x26c46a0
GameCore::AI::BehaviorTree::Blackboard::~Blackboard() {
    /* XP2 assembly
    0x26c46a0: push   rbx
    0x26c46a1: mov    rbx,rdi
    0x26c46a4: lea    rdi,[rbx+0x200]
    0x26c46ab: call   1f648c0 <GameCore::AI::BehaviorTree::StringTable::~StringTable()@plt>
    0x26c46b0: lea    rdi,[rbx+0x1e8]
    0x26c46b7: call   1fa3240 <Types::Vector<GameCore::AI::BehaviorTree::Blackboard::JobHolder, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c46bc: lea    rdi,[rbx+0x160]
    0x26c46c3: call   1edb400 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::~BlackboardVector()@plt>
    0x26c46c8: lea    rdi,[rbx+0x140]
    0x26c46cf: call   1e58030 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::~BlackboardVector()@plt>
    0x26c46d4: lea    rdi,[rbx+0x120]
    0x26c46db: call   1e45e90 <GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> >::~BlackboardVector()@plt>
    0x26c46e0: lea    rdi,[rbx+0x100]
    0x26c46e7: call   1f44dc0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::~BlackboardVector()@plt>
    0x26c46ec: lea    rdi,[rbx+0xe0]
    0x26c46f3: call   1f33350 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::~BlackboardVector()@plt>
    0x26c46f8: lea    rdi,[rbx+0xc0]
    0x26c46ff: call   1f84940 <GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~BlackboardVector()@plt>
    0x26c4704: lea    rdi,[rbx+0xa0]
    0x26c470b: call   1e94890 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::~BlackboardVector()@plt>
    0x26c4710: mov    rdi,rbx
    0x26c4713: sub    rdi,0xffffffffffffff80
    0x26c4717: call   1e673d0 <GameCore::AI::BehaviorTree::BlackboardVector<bool>::~BlackboardVector()@plt>
    0x26c471c: lea    rdi,[rbx+0x60]
    0x26c4720: call   1eed290 <GameCore::AI::BehaviorTree::BlackboardVector<int>::~BlackboardVector()@plt>
    0x26c4725: lea    rdi,[rbx+0x40]
    0x26c4729: call   1e65490 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::~BlackboardVector()@plt>
    0x26c472e: lea    rdi,[rbx+0x20]
    0x26c4732: call   1e20c40 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::~BlackboardVector()@plt>
    0x26c4737: mov    rdi,rbx
    0x26c473a: pop    rbx
    0x26c473b: jmp    1f7c2a0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::~BlackboardVector()@plt>
    */
    throw "TODO: reconstruct 0x26c46a0";
}
// XP2 pending 0x26c4740
void GameCore::AI::BehaviorTree::Blackboard::Initialize() {
    /* XP2 assembly
    0x26c4740: push   rbx
    0x26c4741: mov    rbx,rdi
    0x26c4744: mov    esi,0x14
    0x26c4749: call   1f20c40 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::reserve(unsigned long)@plt>
    0x26c474e: lea    rdi,[rbx+0x20]
    0x26c4752: mov    esi,0x14
    0x26c4757: call   1ee5ff0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::reserve(unsigned long)@plt>
    0x26c475c: lea    rdi,[rbx+0x40]
    0x26c4760: mov    esi,0x14
    0x26c4765: call   1e802d0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::reserve(unsigned long)@plt>
    0x26c476a: lea    rdi,[rbx+0x60]
    0x26c476e: mov    esi,0x14
    0x26c4773: call   1f7af20 <GameCore::AI::BehaviorTree::BlackboardVector<int>::reserve(unsigned long)@plt>
    0x26c4778: mov    rdi,rbx
    0x26c477b: sub    rdi,0xffffffffffffff80
    0x26c477f: mov    esi,0x14
    0x26c4784: call   1e01830 <GameCore::AI::BehaviorTree::BlackboardVector<bool>::reserve(unsigned long)@plt>
    0x26c4789: lea    rdi,[rbx+0xa0]
    0x26c4790: mov    esi,0x14
    0x26c4795: call   1e179b0 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::reserve(unsigned long)@plt>
    0x26c479a: lea    rdi,[rbx+0xc0]
    0x26c47a1: mov    esi,0x14
    0x26c47a6: call   1e7a790 <GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::reserve(unsigned long)@plt>
    0x26c47ab: lea    rdi,[rbx+0xe0]
    0x26c47b2: mov    esi,0x14
    0x26c47b7: call   1e822c0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::reserve(unsigned long)@plt>
    0x26c47bc: lea    rdi,[rbx+0x100]
    0x26c47c3: mov    esi,0x14
    0x26c47c8: call   1e302f0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::reserve(unsigned long)@plt>
    0x26c47cd: lea    rdi,[rbx+0x120]
    0x26c47d4: mov    esi,0x14
    0x26c47d9: call   1f53250 <GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> >::reserve(unsigned long)@plt>
    0x26c47de: lea    rdi,[rbx+0x140]
    0x26c47e5: mov    esi,0x14
    0x26c47ea: call   1ec8d50 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::reserve(unsigned long)@plt>
    0x26c47ef: add    rbx,0x160
    0x26c47f6: mov    esi,0x14
    0x26c47fb: mov    rdi,rbx
    0x26c47fe: pop    rbx
    0x26c47ff: jmp    1ead1a0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x26c4740";
}
// XP2 pending 0x26c4810
void GameCore::AI::BehaviorTree::Blackboard::Clear() {
    /* XP2 assembly
    0x26c4810: push   rbx
    0x26c4811: mov    rbx,rdi
    0x26c4814: call   1f98660 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::clear()@plt>
    0x26c4819: lea    rdi,[rbx+0x20]
    0x26c481d: call   1f56a40 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::clear()@plt>
    0x26c4822: lea    rdi,[rbx+0x40]
    0x26c4826: call   1fb4760 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::clear()@plt>
    0x26c482b: lea    rdi,[rbx+0x60]
    0x26c482f: call   1ecaa60 <GameCore::AI::BehaviorTree::BlackboardVector<int>::clear()@plt>
    0x26c4834: mov    rdi,rbx
    0x26c4837: sub    rdi,0xffffffffffffff80
    0x26c483b: call   1ee0b70 <GameCore::AI::BehaviorTree::BlackboardVector<bool>::clear()@plt>
    0x26c4840: lea    rdi,[rbx+0xa0]
    0x26c4847: call   1ee1e90 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::clear()@plt>
    0x26c484c: lea    rdi,[rbx+0xc0]
    0x26c4853: call   1e92df0 <GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::clear()@plt>
    0x26c4858: lea    rdi,[rbx+0xe0]
    0x26c485f: call   1e6ae90 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::clear()@plt>
    0x26c4864: lea    rdi,[rbx+0x100]
    0x26c486b: call   1f1ad60 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::clear()@plt>
    0x26c4870: lea    rdi,[rbx+0x120]
    0x26c4877: call   1e8ba60 <GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> >::clear()@plt>
    0x26c487c: lea    rdi,[rbx+0x140]
    0x26c4883: call   1eac170 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::clear()@plt>
    0x26c4888: lea    rdi,[rbx+0x160]
    0x26c488f: call   1f64720 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::clear()@plt>
    0x26c4894: lea    rdi,[rbx+0x200]
    0x26c489b: call   1ed40c0 <GameCore::AI::BehaviorTree::StringTable::Clear()@plt>
    0x26c48a0: add    rbx,0x1e8
    0x26c48a7: mov    rdi,rbx
    0x26c48aa: pop    rbx
    0x26c48ab: jmp    1e08710 <Types::Vector<GameCore::AI::BehaviorTree::Blackboard::JobHolder, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    */
    throw "TODO: reconstruct 0x26c4810";
}
// XP2 pending 0x26c48c0
void GameCore::AI::BehaviorTree::Blackboard::CleanJobs() {
    /* XP2 assembly
    0x26c48c0: push   rbp
    0x26c48c1: push   r14
    0x26c48c3: push   rbx
    0x26c48c4: mov    rbx,rdi
    0x26c48c7: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26c48cc: mov    rdi,rax
    0x26c48cf: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26c48d4: mov    r14d,eax
    0x26c48d7: add    rbx,0x1e8
    0x26c48de: mov    rdi,rbx
    0x26c48e1: call   1f37350 <Types::Vector<GameCore::AI::BehaviorTree::Blackboard::JobHolder, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26c48e6: mov    rbp,rax
    0x26c48e9: jmp    26c48f4
    0x26c48eb: nop    DWORD PTR [rax+rax*1+0x0]
    0x26c48f0: add    rbp,0x10
    0x26c48f4: mov    rdi,rbx
    0x26c48f7: call   1ec5540 <Types::Vector<GameCore::AI::BehaviorTree::Blackboard::JobHolder, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26c48fc: cmp    rbp,rax
    0x26c48ff: je     26c491b
    0x26c4901: cmp    DWORD PTR [rbp+0x0],r14d
    0x26c4905: jge    26c48f0
    0x26c4907: mov    rdi,rbx
    0x26c490a: mov    rsi,rbp
    0x26c490d: call   1edbff0 <Types::Vector<GameCore::AI::BehaviorTree::Blackboard::JobHolder, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::BehaviorTree::Blackboard::JobHolder*)@plt>
    0x26c4912: mov    rbp,rax
    0x26c4915: add    rbp,0xfffffffffffffff0
    0x26c4919: jmp    26c48f0
    0x26c491b: pop    rbx
    0x26c491c: pop    r14
    0x26c491e: pop    rbp
    0x26c491f: ret
    */
    throw "TODO: reconstruct 0x26c48c0";
}
// XP2 pending 0x26c4920
int GameCore::AI::BehaviorTree::Blackboard::AddJobs(Platform::Job * jobs) {
    /* XP2 assembly
    0x26c4920: push   r14
    0x26c4922: push   rbx
    0x26c4923: sub    rsp,0x18
    0x26c4927: mov    r14,rsi
    0x26c492a: mov    rbx,rdi
    0x26c492d: lea    rdi,[rsp+0x8]
    0x26c4932: call   1e9c6d0 <GameCore::AI::BehaviorTree::Blackboard::JobHolder::JobHolder()@plt>
    0x26c4937: mov    eax,DWORD PTR [rbx+0x1e0]
    0x26c493d: lea    ecx,[rax+0x1]
    0x26c4940: mov    DWORD PTR [rbx+0x1e0],ecx
    0x26c4946: mov    DWORD PTR [rsp+0xc],eax
    0x26c494a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26c494f: mov    rdi,rax
    0x26c4952: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26c4957: mov    DWORD PTR [rsp+0x8],eax
    0x26c495b: mov    QWORD PTR [rsp+0x10],r14
    0x26c4960: add    rbx,0x1e8
    0x26c4967: lea    rsi,[rsp+0x8]
    0x26c496c: mov    rdi,rbx
    0x26c496f: call   1e94520 <Types::Vector<GameCore::AI::BehaviorTree::Blackboard::JobHolder, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::Blackboard::JobHolder const&)@plt>
    0x26c4974: mov    eax,DWORD PTR [rsp+0xc]
    0x26c4978: add    rsp,0x18
    0x26c497c: pop    rbx
    0x26c497d: pop    r14
    0x26c497f: ret
    0x26c4980: mov    rdi,rax
    0x26c4983: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26c4920";
}
// XP2 pending 0x26c4990
Platform::Job * GameCore::AI::BehaviorTree::Blackboard::GetJobs(int jobNumber) {
    /* XP2 assembly
    0x26c4990: push   rbp
    0x26c4991: push   r14
    0x26c4993: push   rbx
    0x26c4994: mov    ebp,esi
    0x26c4996: mov    r14,rdi
    0x26c4999: add    r14,0x1e8
    0x26c49a0: mov    rdi,r14
    0x26c49a3: call   1f37350 <Types::Vector<GameCore::AI::BehaviorTree::Blackboard::JobHolder, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26c49a8: mov    rbx,rax
    0x26c49ab: mov    rdi,r14
    0x26c49ae: call   1ec5540 <Types::Vector<GameCore::AI::BehaviorTree::Blackboard::JobHolder, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26c49b3: mov    rcx,rax
    0x26c49b6: xor    eax,eax
    0x26c49b8: cmp    rbx,rcx
    0x26c49bb: je     26c49d4
    0x26c49bd: nop    DWORD PTR [rax]
    0x26c49c0: cmp    DWORD PTR [rbx+0x4],ebp
    0x26c49c3: je     26c49d0
    0x26c49c5: add    rbx,0x10
    0x26c49c9: cmp    rcx,rbx
    0x26c49cc: jne    26c49c0
    0x26c49ce: jmp    26c49d4
    0x26c49d0: mov    rax,QWORD PTR [rbx+0x8]
    0x26c49d4: pop    rbx
    0x26c49d5: pop    r14
    0x26c49d7: pop    rbp
    0x26c49d8: ret
    */
    throw "TODO: reconstruct 0x26c4990";
}
// XP2 pending 0x26c4270
AutoVariableString GameCore::AI::BehaviorTree::Blackboard::toString() const {
    /* XP2 assembly
    0x26c4270: push   r14
    0x26c4272: push   rbx
    0x26c4273: push   rax
    0x26c4274: mov    rbx,rdi
    0x26c4277: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x26c427c: mov    esi,0x40
    0x26c4281: mov    rdi,rbx
    0x26c4284: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x26c4289: mov    rax,rbx
    0x26c428c: add    rsp,0x8
    0x26c4290: pop    rbx
    0x26c4291: pop    r14
    0x26c4293: ret
    0x26c4294: mov    r14,rax
    0x26c4297: mov    rdi,rbx
    0x26c429a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26c429f: mov    rdi,r14
    0x26c42a2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26c4270";
}
// XP2 pending 0x26c3a00
void GameCore::AI::BehaviorTree::Blackboard::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26c3a00: push   rbp
    0x26c3a01: push   r15
    0x26c3a03: push   r14
    0x26c3a05: push   r13
    0x26c3a07: push   r12
    0x26c3a09: push   rbx
    0x26c3a0a: sub    rsp,0x138
    0x26c3a11: mov    r14,rsi
    0x26c3a14: mov    r12,rdi
    0x26c3a17: lea    rsi,[rsp+0xc]
    0x26c3a1c: mov    rdi,r14
    0x26c3a1f: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x26c3a24: lea    rsi,[r12+0x200]
    0x26c3a2c: mov    rdi,r14
    0x26c3a2f: call   1f559f0 <Serialization::operator>>(Serialization::IStream&, GameCore::AI::BehaviorTree::StringTable&)@plt>
    0x26c3a34: cmp    DWORD PTR [rsp+0xc],0x2
    0x26c3a39: ja     26c3ff3
    0x26c3a3f: lea    rbx,[rsp+0x120]
    0x26c3a47: mov    rdi,rbx
    0x26c3a4a: call   1f0a2c0 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c3a4f: mov    rdi,r14
    0x26c3a52: mov    rsi,rbx
    0x26c3a55: call   1f93e40 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26c3a5a: lea    r15,[rsp+0x120]
    0x26c3a62: mov    rdi,r15
    0x26c3a65: call   1f7fc90 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26c3a6a: mov    rbx,rax
    0x26c3a6d: mov    rdi,r15
    0x26c3a70: call   1e557f0 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26c3a75: mov    r15,rax
    0x26c3a78: cmp    rbx,r15
    0x26c3a7b: je     26c3a9c
    0x26c3a7d: nop    DWORD PTR [rax]
    0x26c3a80: mov    rdi,r12
    0x26c3a83: call   1e78ca0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::emplace()@plt>
    0x26c3a88: mov    rdi,rax
    0x26c3a8b: mov    rsi,rbx
    0x26c3a8e: call   1e103e0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26c3a93: add    rbx,0x18
    0x26c3a97: cmp    r15,rbx
    0x26c3a9a: jne    26c3a80
    0x26c3a9c: lea    rdi,[rsp+0x108]
    0x26c3aa4: call   1e85390 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c3aa9: lea    rsi,[rsp+0x108]
    0x26c3ab1: mov    rdi,r14
    0x26c3ab4: call   1e9bb40 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26c3ab9: lea    r15,[rsp+0x108]
    0x26c3ac1: mov    rdi,r15
    0x26c3ac4: call   1e96430 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26c3ac9: mov    rbx,rax
    0x26c3acc: mov    rdi,r15
    0x26c3acf: call   1ea4ac0 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26c3ad4: mov    r15,rax
    0x26c3ad7: cmp    rbx,r15
    0x26c3ada: je     26c3b0c
    0x26c3adc: lea    r13,[r12+0x20]
    0x26c3ae1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26c3af0: mov    rdi,r13
    0x26c3af3: call   1ecf010 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::emplace()@plt>
    0x26c3af8: mov    rdi,rax
    0x26c3afb: mov    rsi,rbx
    0x26c3afe: call   1e76a70 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26c3b03: add    rbx,0x18
    0x26c3b07: cmp    r15,rbx
    0x26c3b0a: jne    26c3af0
    0x26c3b0c: lea    rdi,[rsp+0xf0]
    0x26c3b14: call   1f91be0 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c3b19: lea    rsi,[rsp+0xf0]
    0x26c3b21: mov    rdi,r14
    0x26c3b24: call   1fb5cd0 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26c3b29: lea    r15,[rsp+0xf0]
    0x26c3b31: mov    rdi,r15
    0x26c3b34: call   1e46010 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26c3b39: mov    rbx,rax
    0x26c3b3c: mov    rdi,r15
    0x26c3b3f: call   1e73ee0 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26c3b44: mov    r15,rax
    0x26c3b47: cmp    rbx,r15
    0x26c3b4a: je     26c3b7c
    0x26c3b4c: lea    r13,[r12+0x40]
    0x26c3b51: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26c3b60: mov    rdi,r13
    0x26c3b63: call   1e18ed0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::emplace()@plt>
    0x26c3b68: mov    rdi,rax
    0x26c3b6b: mov    rsi,rbx
    0x26c3b6e: call   1ef4ee0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26c3b73: add    rbx,0x18
    0x26c3b77: cmp    r15,rbx
    0x26c3b7a: jne    26c3b60
    0x26c3b7c: lea    rdi,[rsp+0xd8]
    0x26c3b84: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c3b89: lea    rsi,[rsp+0xd8]
    0x26c3b91: mov    rdi,r14
    0x26c3b94: call   1ec6c70 <Serialization::IStream& Serialization::operator>><int, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26c3b99: lea    r15,[rsp+0xd8]
    0x26c3ba1: mov    rdi,r15
    0x26c3ba4: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26c3ba9: mov    rbx,rax
    0x26c3bac: mov    rdi,r15
    0x26c3baf: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26c3bb4: mov    r15,rax
    0x26c3bb7: cmp    rbx,r15
    0x26c3bba: je     26c3be5
    0x26c3bbc: lea    r13,[r12+0x60]
    0x26c3bc1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26c3bd0: mov    ebp,DWORD PTR [rbx]
    0x26c3bd2: mov    rdi,r13
    0x26c3bd5: call   1f64fb0 <GameCore::AI::BehaviorTree::BlackboardVector<int>::emplace()@plt>
    0x26c3bda: mov    DWORD PTR [rax],ebp
    0x26c3bdc: add    rbx,0x4
    0x26c3be0: cmp    r15,rbx
    0x26c3be3: jne    26c3bd0
    0x26c3be5: lea    rdi,[rsp+0xc0]
    0x26c3bed: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c3bf2: lea    rsi,[rsp+0xc0]
    0x26c3bfa: mov    rdi,r14
    0x26c3bfd: call   1dfe780 <Serialization::IStream& Serialization::operator>><bool, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26c3c02: lea    r15,[rsp+0xc0]
    0x26c3c0a: mov    rdi,r15
    0x26c3c0d: call   1ea1790 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26c3c12: mov    rbx,rax
    0x26c3c15: mov    rdi,r15
    0x26c3c18: call   1f56fb0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26c3c1d: mov    r15,rax
    0x26c3c20: cmp    rbx,r15
    0x26c3c23: je     26c3c47
    0x26c3c25: mov    r13,r12
    0x26c3c28: sub    r13,0xffffffffffffff80
    0x26c3c2c: nop    DWORD PTR [rax+0x0]
    0x26c3c30: movzx  ebp,BYTE PTR [rbx]
    0x26c3c33: mov    rdi,r13
    0x26c3c36: call   1e740b0 <GameCore::AI::BehaviorTree::BlackboardVector<bool>::emplace()@plt>
    0x26c3c3b: mov    BYTE PTR [rax],bpl
    0x26c3c3e: add    rbx,0x1
    0x26c3c42: cmp    r15,rbx
    0x26c3c45: jne    26c3c30
    0x26c3c47: lea    rdi,[rsp+0xa8]
    0x26c3c4f: call   1f42af0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c3c54: lea    rsi,[rsp+0xa8]
    0x26c3c5c: mov    rdi,r14
    0x26c3c5f: call   1f5feb0 <Serialization::IStream& Serialization::operator>><GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26c3c64: lea    r15,[rsp+0xa8]
    0x26c3c6c: mov    rdi,r15
    0x26c3c6f: call   1e08160 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26c3c74: mov    rbx,rax
    0x26c3c77: mov    rdi,r15
    0x26c3c7a: call   1edd650 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26c3c7f: mov    r15,rax
    0x26c3c82: cmp    rbx,r15
    0x26c3c85: je     26c3ca7
    0x26c3c87: lea    r13,[r12+0xa0]
    0x26c3c8f: nop
    0x26c3c90: mov    rdi,r13
    0x26c3c93: call   1fa54f0 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::emplace()@plt>
    0x26c3c98: mov    rcx,QWORD PTR [rbx]
    0x26c3c9b: mov    QWORD PTR [rax],rcx
    0x26c3c9e: add    rbx,0x8
    0x26c3ca2: cmp    r15,rbx
    0x26c3ca5: jne    26c3c90
    0x26c3ca7: lea    rdi,[rsp+0x90]
    0x26c3caf: call   1e5d3f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c3cb4: lea    rsi,[rsp+0x90]
    0x26c3cbc: mov    rdi,r14
    0x26c3cbf: call   1e9a5a0 <Serialization::IStream& Serialization::operator>><String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26c3cc4: lea    r15,[rsp+0x90]
    0x26c3ccc: mov    rdi,r15
    0x26c3ccf: call   1f5c030 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26c3cd4: mov    rbx,rax
    0x26c3cd7: mov    rdi,r15
    0x26c3cda: call   1f125e0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26c3cdf: mov    r15,rax
    0x26c3ce2: cmp    rbx,r15
    0x26c3ce5: je     26c3d0c
    0x26c3ce7: lea    r13,[r12+0xc0]
    0x26c3cef: nop
    0x26c3cf0: mov    rdi,r13
    0x26c3cf3: call   1f43c30 <GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::emplace()@plt>
    0x26c3cf8: mov    rdi,rax
    0x26c3cfb: mov    rsi,rbx
    0x26c3cfe: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26c3d03: add    rbx,0x8
    0x26c3d07: cmp    r15,rbx
    0x26c3d0a: jne    26c3cf0
    0x26c3d0c: lea    rdi,[rsp+0x78]
    0x26c3d11: call   1e9a250 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c3d16: lea    rsi,[rsp+0x78]
    0x26c3d1b: mov    rdi,r14
    0x26c3d1e: call   1e74ac0 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26c3d23: lea    r15,[rsp+0x78]
    0x26c3d28: mov    rdi,r15
    0x26c3d2b: call   1e9ad10 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26c3d30: mov    rbx,rax
    0x26c3d33: mov    rdi,r15
    0x26c3d36: call   1f2dc20 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26c3d3b: mov    r15,rax
    0x26c3d3e: cmp    rbx,r15
    0x26c3d41: je     26c3d67
    0x26c3d43: lea    r13,[r12+0xe0]
    0x26c3d4b: mov    rdi,r13
    0x26c3d4e: call   1f05890 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::emplace()@plt>
    0x26c3d53: mov    rdi,rax
    0x26c3d56: mov    rsi,rbx
    0x26c3d59: call   1e7a030 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26c3d5e: add    rbx,0x18
    0x26c3d62: cmp    r15,rbx
    0x26c3d65: jne    26c3d4b
    0x26c3d67: lea    rdi,[rsp+0x60]
    0x26c3d6c: call   1f36010 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c3d71: lea    rsi,[rsp+0x60]
    0x26c3d76: mov    rdi,r14
    0x26c3d79: call   1f77000 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26c3d7e: lea    r15,[rsp+0x60]
    0x26c3d83: mov    rdi,r15
    0x26c3d86: call   1f2c720 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26c3d8b: mov    rbx,rax
    0x26c3d8e: mov    rdi,r15
    0x26c3d91: call   1e7da90 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26c3d96: mov    r15,rax
    0x26c3d99: cmp    rbx,r15
    0x26c3d9c: je     26c3dc2
    0x26c3d9e: lea    r13,[r12+0x100]
    0x26c3da6: mov    rdi,r13
    0x26c3da9: call   1fa9920 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::emplace()@plt>
    0x26c3dae: mov    rdi,rax
    0x26c3db1: mov    rsi,rbx
    0x26c3db4: call   1e1d490 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26c3db9: add    rbx,0x18
    0x26c3dbd: cmp    r15,rbx
    0x26c3dc0: jne    26c3da6
    0x26c3dc2: lea    rdi,[rsp+0x48]
    0x26c3dc7: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c3dcc: mov    edx,DWORD PTR [rsp+0xc]
    0x26c3dd0: mov    DWORD PTR [rsp+0x10],0x2
    0x26c3dd8: lea    rcx,[rsp+0x10]
    0x26c3ddd: lea    rsi,[rsp+0x48]
    0x26c3de2: mov    rdi,r14
    0x26c3de5: mov    r8,rsi
    0x26c3de8: call   1ebb890 <Serialization::IStream& Serialization::ReadVersioned<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&>(Serialization::IStream&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&, int, int&&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26c3ded: lea    r15,[rsp+0x48]
    0x26c3df2: mov    rdi,r15
    0x26c3df5: call   1e8fa70 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26c3dfa: mov    rbx,rax
    0x26c3dfd: mov    rdi,r15
    0x26c3e00: call   1f3c9e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26c3e05: mov    r15,rax
    0x26c3e08: cmp    rbx,r15
    0x26c3e0b: je     26c3e31
    0x26c3e0d: lea    r13,[r12+0x120]
    0x26c3e15: mov    rdi,r13
    0x26c3e18: call   1e2d1c0 <GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> >::emplace()@plt>
    0x26c3e1d: mov    rdi,rax
    0x26c3e20: mov    rsi,rbx
    0x26c3e23: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x26c3e28: add    rbx,0x4
    0x26c3e2c: cmp    r15,rbx
    0x26c3e2f: jne    26c3e15
    0x26c3e31: cmp    DWORD PTR [rsp+0xc],0x2
    0x26c3e36: jae    26c3eab
    0x26c3e38: lea    rdi,[rsp+0x10]
    0x26c3e3d: call   1e9e2d0 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c3e42: lea    rsi,[rsp+0x10]
    0x26c3e47: mov    rdi,r14
    0x26c3e4a: call   1e848b0 <Serialization::IStream& Serialization::operator>><float, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26c3e4f: lea    rbx,[rsp+0x10]
    0x26c3e54: mov    rdi,rbx
    0x26c3e57: call   1e13180 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26c3e5c: mov    r15,rax
    0x26c3e5f: mov    rdi,rbx
    0x26c3e62: call   1ea1110 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26c3e67: mov    rbx,rax
    0x26c3e6a: cmp    r15,rbx
    0x26c3e6d: je     26c3ea1
    0x26c3e6f: lea    r13,[r12+0x120]
    0x26c3e77: movss  xmm0,DWORD PTR [r15]
    0x26c3e7c: movss  DWORD PTR [rsp+0x2c],xmm0
    0x26c3e82: mov    rdi,r13
    0x26c3e85: call   1e2d1c0 <GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> >::emplace()@plt>
    0x26c3e8a: mov    rdi,rax
    0x26c3e8d: movss  xmm0,DWORD PTR [rsp+0x2c]
    0x26c3e93: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x26c3e98: add    r15,0x4
    0x26c3e9c: cmp    rbx,r15
    0x26c3e9f: jne    26c3e77
    0x26c3ea1: lea    rdi,[rsp+0x10]
    0x26c3ea6: call   1e8b8d0 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c3eab: lea    rdi,[rsp+0x10]
    0x26c3eb0: call   1e16250 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c3eb5: lea    rsi,[rsp+0x10]
    0x26c3eba: mov    rdi,r14
    0x26c3ebd: call   1f34840 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26c3ec2: lea    r15,[rsp+0x10]
    0x26c3ec7: mov    rdi,r15
    0x26c3eca: call   1e79b90 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26c3ecf: mov    rbx,rax
    0x26c3ed2: mov    rdi,r15
    0x26c3ed5: call   1e16ab0 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26c3eda: mov    r15,rax
    0x26c3edd: cmp    rbx,r15
    0x26c3ee0: je     26c3f06
    0x26c3ee2: lea    r13,[r12+0x140]
    0x26c3eea: mov    rdi,r13
    0x26c3eed: call   1e450d0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::emplace()@plt>
    0x26c3ef2: mov    rdi,rax
    0x26c3ef5: mov    rsi,rbx
    0x26c3ef8: call   1ead670 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26c3efd: add    rbx,0x18
    0x26c3f01: cmp    r15,rbx
    0x26c3f04: jne    26c3eea
    0x26c3f06: lea    rdi,[rsp+0x30]
    0x26c3f0b: call   1ec9aa0 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26c3f10: lea    rsi,[rsp+0x30]
    0x26c3f15: mov    rdi,r14
    0x26c3f18: call   1e24900 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26c3f1d: lea    r15,[rsp+0x30]
    0x26c3f22: mov    rdi,r15
    0x26c3f25: call   1e12290 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26c3f2a: mov    rbx,rax
    0x26c3f2d: mov    rdi,r15
    0x26c3f30: call   1edc000 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26c3f35: mov    r15,rax
    0x26c3f38: cmp    rbx,r15
    0x26c3f3b: je     26c3f61
    0x26c3f3d: lea    r13,[r12+0x160]
    0x26c3f45: mov    rdi,r13
    0x26c3f48: call   1e13920 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::emplace()@plt>
    0x26c3f4d: mov    rdi,rax
    0x26c3f50: mov    rsi,rbx
    0x26c3f53: call   1f40f00 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26c3f58: add    rbx,0x18
    0x26c3f5c: cmp    r15,rbx
    0x26c3f5f: jne    26c3f45
    0x26c3f61: lea    rdi,[rsp+0x30]
    0x26c3f66: call   1e850b0 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c3f6b: lea    rdi,[rsp+0x10]
    0x26c3f70: call   1e717d0 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c3f75: lea    rdi,[rsp+0x48]
    0x26c3f7a: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c3f7f: lea    rdi,[rsp+0x60]
    0x26c3f84: call   1e804a0 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c3f89: lea    rdi,[rsp+0x78]
    0x26c3f8e: call   1ebeaf0 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c3f93: lea    rdi,[rsp+0x90]
    0x26c3f9b: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c3fa0: lea    rdi,[rsp+0xa8]
    0x26c3fa8: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c3fad: lea    rdi,[rsp+0xc0]
    0x26c3fb5: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c3fba: lea    rdi,[rsp+0xd8]
    0x26c3fc2: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c3fc7: lea    rdi,[rsp+0xf0]
    0x26c3fcf: call   1ed6d80 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c3fd4: lea    rdi,[rsp+0x108]
    0x26c3fdc: call   1eddc30 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c3fe1: lea    rdi,[rsp+0x120]
    0x26c3fe9: call   1fada80 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c3fee: jmp    26c40a4
    0x26c3ff3: mov    rdi,r14
    0x26c3ff6: mov    rsi,r12
    0x26c3ff9: call   1f271e0 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::IStream&, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >&)@plt>
    0x26c3ffe: lea    rsi,[r12+0x20]
    0x26c4003: mov    rdi,r14
    0x26c4006: call   1ef68b0 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::IStream&, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >&)@plt>
    0x26c400b: lea    rsi,[r12+0x40]
    0x26c4010: mov    rdi,r14
    0x26c4013: call   1f15d10 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::IStream&, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >&)@plt>
    0x26c4018: lea    rsi,[r12+0x60]
    0x26c401d: mov    rdi,r14
    0x26c4020: call   1f96750 <Serialization::IStream& Serialization::operator>><int>(Serialization::IStream&, GameCore::AI::BehaviorTree::BlackboardVector<int>&)@plt>
    0x26c4025: mov    rsi,r12
    0x26c4028: sub    rsi,0xffffffffffffff80
    0x26c402c: mov    rdi,r14
    0x26c402f: call   1f082b0 <Serialization::IStream& Serialization::operator>><bool>(Serialization::IStream&, GameCore::AI::BehaviorTree::BlackboardVector<bool>&)@plt>
    0x26c4034: lea    rsi,[r12+0xa0]
    0x26c403c: mov    rdi,r14
    0x26c403f: call   1f32230 <Serialization::IStream& Serialization::operator>><GameCore::PlotCoord>(Serialization::IStream&, GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>&)@plt>
    0x26c4044: lea    rsi,[r12+0xc0]
    0x26c404c: mov    rdi,r14
    0x26c404f: call   1f1e7c0 <Serialization::IStream& Serialization::operator>><String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >(Serialization::IStream&, GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >&)@plt>
    0x26c4054: lea    rsi,[r12+0xe0]
    0x26c405c: mov    rdi,r14
    0x26c405f: call   1edaeb0 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::IStream&, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >&)@plt>
    0x26c4064: lea    rsi,[r12+0x100]
    0x26c406c: mov    rdi,r14
    0x26c406f: call   1ea7860 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::IStream&, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >&)@plt>
    0x26c4074: lea    rsi,[r12+0x120]
    0x26c407c: mov    rdi,r14
    0x26c407f: call   1f66e60 <Serialization::IStream& Serialization::operator>><FixedPointT<8u> >(Serialization::IStream&, GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> >&)@plt>
    0x26c4084: lea    rsi,[r12+0x140]
    0x26c408c: mov    rdi,r14
    0x26c408f: call   1e24d10 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::IStream&, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >&)@plt>
    0x26c4094: lea    rsi,[r12+0x160]
    0x26c409c: mov    rdi,r14
    0x26c409f: call   1facc10 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::IStream&, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >&)@plt>
    0x26c40a4: add    r12,0x1e0
    0x26c40ab: mov    rdi,r14
    0x26c40ae: mov    rsi,r12
    0x26c40b1: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26c40b6: add    rsp,0x138
    0x26c40bd: pop    rbx
    0x26c40be: pop    r12
    0x26c40c0: pop    r13
    0x26c40c2: pop    r14
    0x26c40c4: pop    r15
    0x26c40c6: pop    rbp
    0x26c40c7: ret
    0x26c40c8: jmp    26c413f
    0x26c40ca: jmp    26c415d
    0x26c40cf: jmp    26c414e
    0x26c40d1: jmp    26c416c
    0x26c40d6: jmp    26c415d
    0x26c40db: jmp    26c416c
    0x26c40e0: jmp    26c416c
    0x26c40e5: jmp    26c417b
    0x26c40ea: jmp    26c417b
    0x26c40ef: jmp    26c418a
    0x26c40f4: jmp    26c418a
    0x26c40f9: jmp    26c4199
    0x26c40fe: jmp    26c4199
    0x26c4103: jmp    26c41ab
    0x26c4108: jmp    26c41ab
    0x26c410d: jmp    26c41bd
    0x26c4112: jmp    26c41bd
    0x26c4117: jmp    26c41cf
    0x26c411c: jmp    26c41cf
    0x26c4121: jmp    26c41e1
    0x26c4126: jmp    26c41e1
    0x26c412b: jmp    26c41f3
    0x26c4130: jmp    26c41f3
    0x26c4135: jmp    26c4205
    0x26c413a: jmp    26c4205
    0x26c413f: mov    rbx,rax
    0x26c4142: lea    rdi,[rsp+0x30]
    0x26c4147: call   1e850b0 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c414c: jmp    26c4160
    0x26c414e: mov    rbx,rax
    0x26c4151: lea    rdi,[rsp+0x10]
    0x26c4156: call   1e8b8d0 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c415b: jmp    26c416f
    0x26c415d: mov    rbx,rax
    0x26c4160: lea    rdi,[rsp+0x10]
    0x26c4165: call   1e717d0 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c416a: jmp    26c416f
    0x26c416c: mov    rbx,rax
    0x26c416f: lea    rdi,[rsp+0x48]
    0x26c4174: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c4179: jmp    26c417e
    0x26c417b: mov    rbx,rax
    0x26c417e: lea    rdi,[rsp+0x60]
    0x26c4183: call   1e804a0 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c4188: jmp    26c418d
    0x26c418a: mov    rbx,rax
    0x26c418d: lea    rdi,[rsp+0x78]
    0x26c4192: call   1ebeaf0 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c4197: jmp    26c419c
    0x26c4199: mov    rbx,rax
    0x26c419c: lea    rdi,[rsp+0x90]
    0x26c41a4: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c41a9: jmp    26c41ae
    0x26c41ab: mov    rbx,rax
    0x26c41ae: lea    rdi,[rsp+0xa8]
    0x26c41b6: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c41bb: jmp    26c41c0
    0x26c41bd: mov    rbx,rax
    0x26c41c0: lea    rdi,[rsp+0xc0]
    0x26c41c8: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c41cd: jmp    26c41d2
    0x26c41cf: mov    rbx,rax
    0x26c41d2: lea    rdi,[rsp+0xd8]
    0x26c41da: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c41df: jmp    26c41e4
    0x26c41e1: mov    rbx,rax
    0x26c41e4: lea    rdi,[rsp+0xf0]
    0x26c41ec: call   1ed6d80 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c41f1: jmp    26c41f6
    0x26c41f3: mov    rbx,rax
    0x26c41f6: lea    rdi,[rsp+0x108]
    0x26c41fe: call   1eddc30 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c4203: jmp    26c4208
    0x26c4205: mov    rbx,rax
    0x26c4208: lea    rdi,[rsp+0x120]
    0x26c4210: call   1fada80 <Types::Vector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26c4215: mov    rdi,rbx
    0x26c4218: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26c3a00";
}
// XP2 pending 0x26c38f0
void GameCore::AI::BehaviorTree::Blackboard::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26c38f0: push   r14
    0x26c38f2: push   rbx
    0x26c38f3: push   rax
    0x26c38f4: mov    rbx,rsi
    0x26c38f7: mov    r14,rdi
    0x26c38fa: mov    DWORD PTR [rsp+0x4],0x3
    0x26c3902: lea    rsi,[rsp+0x4]
    0x26c3907: mov    rdi,rbx
    0x26c390a: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26c390f: lea    rsi,[r14+0x200]
    0x26c3916: mov    rdi,rbx
    0x26c3919: call   1f28bb0 <Serialization::operator<<(Serialization::OStream&, GameCore::AI::BehaviorTree::StringTable const&)@plt>
    0x26c391e: mov    rdi,rbx
    0x26c3921: mov    rsi,r14
    0x26c3924: call   1e67e70 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::OStream&, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26c3929: lea    rsi,[r14+0x20]
    0x26c392d: mov    rdi,rbx
    0x26c3930: call   1ed7ab0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::OStream&, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26c3935: lea    rsi,[r14+0x40]
    0x26c3939: mov    rdi,rbx
    0x26c393c: call   1e025e0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::OStream&, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26c3941: lea    rsi,[r14+0x60]
    0x26c3945: mov    rdi,rbx
    0x26c3948: call   1e01900 <Serialization::OStream& Serialization::operator<< <int>(Serialization::OStream&, GameCore::AI::BehaviorTree::BlackboardVector<int> const&)@plt>
    0x26c394d: mov    rsi,r14
    0x26c3950: sub    rsi,0xffffffffffffff80
    0x26c3954: mov    rdi,rbx
    0x26c3957: call   1e58380 <Serialization::OStream& Serialization::operator<< <bool>(Serialization::OStream&, GameCore::AI::BehaviorTree::BlackboardVector<bool> const&)@plt>
    0x26c395c: lea    rsi,[r14+0xa0]
    0x26c3963: mov    rdi,rbx
    0x26c3966: call   1e17580 <Serialization::OStream& Serialization::operator<< <GameCore::PlotCoord>(Serialization::OStream&, GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord> const&)@plt>
    0x26c396b: lea    rsi,[r14+0xc0]
    0x26c3972: mov    rdi,rbx
    0x26c3975: call   1ee3e70 <Serialization::OStream& Serialization::operator<< <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >(Serialization::OStream&, GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> > const&)@plt>
    0x26c397a: lea    rsi,[r14+0xe0]
    0x26c3981: mov    rdi,rbx
    0x26c3984: call   1edfd60 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::OStream&, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26c3989: lea    rsi,[r14+0x100]
    0x26c3990: mov    rdi,rbx
    0x26c3993: call   1faa5f0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::OStream&, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26c3998: lea    rsi,[r14+0x120]
    0x26c399f: mov    rdi,rbx
    0x26c39a2: call   1ebfcd0 <Serialization::OStream& Serialization::operator<< <FixedPointT<8u> >(Serialization::OStream&, GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> > const&)@plt>
    0x26c39a7: lea    rsi,[r14+0x140]
    0x26c39ae: mov    rdi,rbx
    0x26c39b1: call   1ea6190 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::OStream&, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26c39b6: lea    rsi,[r14+0x160]
    0x26c39bd: mov    rdi,rbx
    0x26c39c0: call   1e59f90 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::OStream&, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26c39c5: lea    rsi,[r14+0x1e0]
    0x26c39cc: mov    rdi,rbx
    0x26c39cf: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26c39d4: add    rsp,0x8
    0x26c39d8: pop    rbx
    0x26c39d9: pop    r14
    0x26c39db: ret
    */
    throw "TODO: reconstruct 0x26c38f0";
}
// XP2 pending 0x26e22c0
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > * GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) {
    /* XP2 assembly
    0x26e22c0: movsxd rax,esi
    0x26e22c3: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26e22cb: ret
    */
    throw "TODO: reconstruct 0x26e22c0";
}
// XP2 pending 0x26e23a0
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > * GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) {
    /* XP2 assembly
    0x26e23a0: movsxd rax,esi
    0x26e23a3: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26e23ab: ret
    */
    throw "TODO: reconstruct 0x26e23a0";
}
// XP2 pending 0x26e2480
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > * GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) {
    /* XP2 assembly
    0x26e2480: movsxd rax,esi
    0x26e2483: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26e248b: ret
    */
    throw "TODO: reconstruct 0x26e2480";
}
// XP2 pending 0x26e2560
GameCore::AI::BehaviorTree::BlackboardVector<int> * GameCore::AI::BehaviorTree::Blackboard::GetList<int>(GameCore::AI::BehaviorTree::DataTypes TYPE) {
    /* XP2 assembly
    0x26e2560: movsxd rax,esi
    0x26e2563: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26e256b: ret
    */
    throw "TODO: reconstruct 0x26e2560";
}
// XP2 pending 0x26e2640
GameCore::AI::BehaviorTree::BlackboardVector<bool> * GameCore::AI::BehaviorTree::Blackboard::GetList<bool>(GameCore::AI::BehaviorTree::DataTypes TYPE) {
    /* XP2 assembly
    0x26e2640: movsxd rax,esi
    0x26e2643: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26e264b: ret
    */
    throw "TODO: reconstruct 0x26e2640";
}
// XP2 pending 0x26e2720
GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord> * GameCore::AI::BehaviorTree::Blackboard::GetList<GameCore::PlotCoord>(GameCore::AI::BehaviorTree::DataTypes TYPE) {
    /* XP2 assembly
    0x26e2720: movsxd rax,esi
    0x26e2723: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26e272b: ret
    */
    throw "TODO: reconstruct 0x26e2720";
}
// XP2 pending 0x26e2800
GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> > * GameCore::AI::BehaviorTree::Blackboard::GetList<String::BasicT<String::BasicStringAlloc, ASCII> >(GameCore::AI::BehaviorTree::DataTypes TYPE) {
    /* XP2 assembly
    0x26e2800: movsxd rax,esi
    0x26e2803: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26e280b: ret
    */
    throw "TODO: reconstruct 0x26e2800";
}
// XP2 pending 0x26e28e0
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > * GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) {
    /* XP2 assembly
    0x26e28e0: movsxd rax,esi
    0x26e28e3: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26e28eb: ret
    */
    throw "TODO: reconstruct 0x26e28e0";
}
// XP2 pending 0x26e29c0
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > * GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) {
    /* XP2 assembly
    0x26e29c0: movsxd rax,esi
    0x26e29c3: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26e29cb: ret
    */
    throw "TODO: reconstruct 0x26e29c0";
}
// XP2 pending 0x26e2aa0
GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> > * GameCore::AI::BehaviorTree::Blackboard::GetList<FixedPointT<8> >(GameCore::AI::BehaviorTree::DataTypes TYPE) {
    /* XP2 assembly
    0x26e2aa0: movsxd rax,esi
    0x26e2aa3: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26e2aab: ret
    */
    throw "TODO: reconstruct 0x26e2aa0";
}
// XP2 pending 0x26e2b80
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > * GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) {
    /* XP2 assembly
    0x26e2b80: movsxd rax,esi
    0x26e2b83: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26e2b8b: ret
    */
    throw "TODO: reconstruct 0x26e2b80";
}
// XP2 pending 0x26e2c60
GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > * GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) {
    /* XP2 assembly
    0x26e2c60: movsxd rax,esi
    0x26e2c63: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26e2c6b: ret
    */
    throw "TODO: reconstruct 0x26e2c60";
}
// XP2 pending 0x26ef550
GameCore::AI::BehaviorTree::BlackboardVector<const bool> * GameCore::AI::BehaviorTree::Blackboard::GetList<const bool>(GameCore::AI::BehaviorTree::DataTypes TYPE) {
    /* XP2 assembly
    0x26ef550: movsxd rax,esi
    0x26ef553: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26ef55b: ret
    */
    throw "TODO: reconstruct 0x26ef550";
}
// XP2 pending 0x26ef560
GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > * GameCore::AI::BehaviorTree::Blackboard::GetList<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) {
    /* XP2 assembly
    0x26ef560: movsxd rax,esi
    0x26ef563: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26ef56b: ret
    */
    throw "TODO: reconstruct 0x26ef560";
}
// XP2 pending 0x26ef570
GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > * GameCore::AI::BehaviorTree::Blackboard::GetList<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) {
    /* XP2 assembly
    0x26ef570: movsxd rax,esi
    0x26ef573: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26ef57b: ret
    */
    throw "TODO: reconstruct 0x26ef570";
}
// XP2 pending 0x26ef580
GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > * GameCore::AI::BehaviorTree::Blackboard::GetList<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) {
    /* XP2 assembly
    0x26ef580: movsxd rax,esi
    0x26ef583: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26ef58b: ret
    */
    throw "TODO: reconstruct 0x26ef580";
}
// XP2 pending 0x26ef590
GameCore::AI::BehaviorTree::BlackboardVector<const GameCore::PlotCoord> * GameCore::AI::BehaviorTree::Blackboard::GetList<const GameCore::PlotCoord>(GameCore::AI::BehaviorTree::DataTypes TYPE) {
    /* XP2 assembly
    0x26ef590: movsxd rax,esi
    0x26ef593: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26ef59b: ret
    */
    throw "TODO: reconstruct 0x26ef590";
}
// XP2 pending 0x26ef5a0
GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > * GameCore::AI::BehaviorTree::Blackboard::GetList<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) {
    /* XP2 assembly
    0x26ef5a0: movsxd rax,esi
    0x26ef5a3: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26ef5ab: ret
    */
    throw "TODO: reconstruct 0x26ef5a0";
}
// XP2 pending 0x26ef5b0
GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > * GameCore::AI::BehaviorTree::Blackboard::GetList<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) {
    /* XP2 assembly
    0x26ef5b0: movsxd rax,esi
    0x26ef5b3: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26ef5bb: ret
    */
    throw "TODO: reconstruct 0x26ef5b0";
}
// XP2 pending 0x26ef5c0
GameCore::AI::BehaviorTree::BlackboardVector<const int> * GameCore::AI::BehaviorTree::Blackboard::GetList<const int>(GameCore::AI::BehaviorTree::DataTypes TYPE) {
    /* XP2 assembly
    0x26ef5c0: movsxd rax,esi
    0x26ef5c3: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26ef5cb: ret
    */
    throw "TODO: reconstruct 0x26ef5c0";
}
// XP2 pending 0x26ef5d0
GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > * GameCore::AI::BehaviorTree::Blackboard::GetList<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) {
    /* XP2 assembly
    0x26ef5d0: movsxd rax,esi
    0x26ef5d3: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26ef5db: ret
    */
    throw "TODO: reconstruct 0x26ef5d0";
}
// XP2 pending 0x26ef5e0
GameCore::AI::BehaviorTree::BlackboardVector<const unsigned int> * GameCore::AI::BehaviorTree::Blackboard::GetList<const unsigned int>(GameCore::AI::BehaviorTree::DataTypes TYPE) {
    /* XP2 assembly
    0x26ef5e0: movsxd rax,esi
    0x26ef5e3: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26ef5eb: ret
    */
    throw "TODO: reconstruct 0x26ef5e0";
}
// XP2 pending 0x26ef5f0
GameCore::AI::BehaviorTree::BlackboardVector<const String::BasicT<String::BasicStringAlloc, ASCII> > * GameCore::AI::BehaviorTree::Blackboard::GetList<const String::BasicT<String::BasicStringAlloc, ASCII> >(GameCore::AI::BehaviorTree::DataTypes TYPE) {
    /* XP2 assembly
    0x26ef5f0: movsxd rax,esi
    0x26ef5f3: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26ef5fb: ret
    */
    throw "TODO: reconstruct 0x26ef5f0";
}
// XP2 pending 0x26ef600
GameCore::AI::BehaviorTree::BlackboardVector<const FixedPointT<8> > * GameCore::AI::BehaviorTree::Blackboard::GetList<const FixedPointT<8> >(GameCore::AI::BehaviorTree::DataTypes TYPE) {
    /* XP2 assembly
    0x26ef600: movsxd rax,esi
    0x26ef603: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26ef60b: ret
    */
    throw "TODO: reconstruct 0x26ef600";
}
// XP2 pending 0x26ef610
GameCore::AI::BehaviorTree::BlackboardVector<unsigned int> * GameCore::AI::BehaviorTree::Blackboard::GetList<unsigned int>(GameCore::AI::BehaviorTree::DataTypes TYPE) {
    /* XP2 assembly
    0x26ef610: movsxd rax,esi
    0x26ef613: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26ef61b: ret
    */
    throw "TODO: reconstruct 0x26ef610";
}
// XP2 pending 0x26ef620
GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > * GameCore::AI::BehaviorTree::Blackboard::GetList<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) {
    /* XP2 assembly
    0x26ef620: movsxd rax,esi
    0x26ef623: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26ef62b: ret
    */
    throw "TODO: reconstruct 0x26ef620";
}
// XP2 pending 0x26e22d0
const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > * GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) const {
    /* XP2 assembly
    0x26e22d0: movsxd rax,esi
    0x26e22d3: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26e22db: ret
    */
    throw "TODO: reconstruct 0x26e22d0";
}
// XP2 pending 0x26e23b0
const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > * GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) const {
    /* XP2 assembly
    0x26e23b0: movsxd rax,esi
    0x26e23b3: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26e23bb: ret
    */
    throw "TODO: reconstruct 0x26e23b0";
}
// XP2 pending 0x26e2490
const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > * GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) const {
    /* XP2 assembly
    0x26e2490: movsxd rax,esi
    0x26e2493: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26e249b: ret
    */
    throw "TODO: reconstruct 0x26e2490";
}
// XP2 pending 0x26e2570
const GameCore::AI::BehaviorTree::BlackboardVector<int> * GameCore::AI::BehaviorTree::Blackboard::GetList<int>(GameCore::AI::BehaviorTree::DataTypes TYPE) const {
    /* XP2 assembly
    0x26e2570: movsxd rax,esi
    0x26e2573: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26e257b: ret
    */
    throw "TODO: reconstruct 0x26e2570";
}
// XP2 pending 0x26e2650
const GameCore::AI::BehaviorTree::BlackboardVector<bool> * GameCore::AI::BehaviorTree::Blackboard::GetList<bool>(GameCore::AI::BehaviorTree::DataTypes TYPE) const {
    /* XP2 assembly
    0x26e2650: movsxd rax,esi
    0x26e2653: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26e265b: ret
    */
    throw "TODO: reconstruct 0x26e2650";
}
// XP2 pending 0x26e2730
const GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord> * GameCore::AI::BehaviorTree::Blackboard::GetList<GameCore::PlotCoord>(GameCore::AI::BehaviorTree::DataTypes TYPE) const {
    /* XP2 assembly
    0x26e2730: movsxd rax,esi
    0x26e2733: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26e273b: ret
    */
    throw "TODO: reconstruct 0x26e2730";
}
// XP2 pending 0x26e2810
const GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> > * GameCore::AI::BehaviorTree::Blackboard::GetList<String::BasicT<String::BasicStringAlloc, ASCII> >(GameCore::AI::BehaviorTree::DataTypes TYPE) const {
    /* XP2 assembly
    0x26e2810: movsxd rax,esi
    0x26e2813: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26e281b: ret
    */
    throw "TODO: reconstruct 0x26e2810";
}
// XP2 pending 0x26e28f0
const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > * GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) const {
    /* XP2 assembly
    0x26e28f0: movsxd rax,esi
    0x26e28f3: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26e28fb: ret
    */
    throw "TODO: reconstruct 0x26e28f0";
}
// XP2 pending 0x26e29d0
const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > * GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) const {
    /* XP2 assembly
    0x26e29d0: movsxd rax,esi
    0x26e29d3: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26e29db: ret
    */
    throw "TODO: reconstruct 0x26e29d0";
}
// XP2 pending 0x26e2ab0
const GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> > * GameCore::AI::BehaviorTree::Blackboard::GetList<FixedPointT<8> >(GameCore::AI::BehaviorTree::DataTypes TYPE) const {
    /* XP2 assembly
    0x26e2ab0: movsxd rax,esi
    0x26e2ab3: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26e2abb: ret
    */
    throw "TODO: reconstruct 0x26e2ab0";
}
// XP2 pending 0x26e2b90
const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > * GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) const {
    /* XP2 assembly
    0x26e2b90: movsxd rax,esi
    0x26e2b93: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26e2b9b: ret
    */
    throw "TODO: reconstruct 0x26e2b90";
}
// XP2 pending 0x26e2c70
const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > * GameCore::AI::BehaviorTree::Blackboard::GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) const {
    /* XP2 assembly
    0x26e2c70: movsxd rax,esi
    0x26e2c73: mov    rax,QWORD PTR [rdi+rax*8+0x180]
    0x26e2c7b: ret
    */
    throw "TODO: reconstruct 0x26e2c70";
}
// XP2 pending 0x26e2da0
uint GameCore::AI::BehaviorTree::Blackboard::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::UNIT_LIST>(const String::Basic & tag, const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > * defaultValue) {
    /* XP2 assembly
    0x26e2da0: push   rbp
    0x26e2da1: push   r15
    0x26e2da3: push   r14
    0x26e2da5: push   r12
    0x26e2da7: push   rbx
    0x26e2da8: sub    rsp,0x20
    0x26e2dac: mov    r15,rdx
    0x26e2daf: mov    rbp,rsi
    0x26e2db2: mov    rbx,rdi
    0x26e2db5: mov    rdi,rbp
    0x26e2db8: call   1e86fd0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Hash() const@plt>
    0x26e2dbd: mov    r14d,eax
    0x26e2dc0: mov    r12,QWORD PTR [rbx+0x180]
    0x26e2dc7: mov    rdi,rbp
    0x26e2dca: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e2dcf: test   rax,rax
    0x26e2dd2: je     26e2e11
    0x26e2dd4: lea    rdi,[rbx+0x200]
    0x26e2ddb: lea    rcx,[rsp+0x4]
    0x26e2de0: xor    edx,edx
    0x26e2de2: mov    esi,r14d
    0x26e2de5: call   1e68bd0 <GameCore::AI::BehaviorTree::StringTable::GetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int&)@plt>
    0x26e2dea: test   al,al
    0x26e2dec: je     26e2e11
    0x26e2dee: test   r15,r15
    0x26e2df1: je     26e2e0a
    0x26e2df3: mov    esi,DWORD PTR [rsp+0x4]
    0x26e2df7: mov    rdi,r12
    0x26e2dfa: call   1edfc30 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::operator[](int)@plt>
    0x26e2dff: mov    rdi,rax
    0x26e2e02: mov    rsi,r15
    0x26e2e05: call   1e103e0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e2e0a: mov    r15d,DWORD PTR [rsp+0x4]
    0x26e2e0f: jmp    26e2e6f
    0x26e2e11: test   r15,r15
    0x26e2e14: je     26e2e26
    0x26e2e16: mov    rdi,r12
    0x26e2e19: mov    rsi,r15
    0x26e2e1c: call   1f7ff60 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::emplace(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e2e21: mov    r15d,eax
    0x26e2e24: jmp    26e2e4b
    0x26e2e26: lea    r15,[rsp+0x8]
    0x26e2e2b: mov    rdi,r15
    0x26e2e2e: call   1e6f6f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26e2e33: mov    rdi,r12
    0x26e2e36: mov    rsi,r15
    0x26e2e39: call   1f7ff60 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::emplace(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e2e3e: mov    r15d,eax
    0x26e2e41: lea    rdi,[rsp+0x8]
    0x26e2e46: call   1f5bf60 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e2e4b: mov    rdi,rbp
    0x26e2e4e: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e2e53: test   rax,rax
    0x26e2e56: je     26e2e6f
    0x26e2e58: add    rbx,0x200
    0x26e2e5f: xor    edx,edx
    0x26e2e61: mov    rdi,rbx
    0x26e2e64: mov    esi,r14d
    0x26e2e67: mov    ecx,r15d
    0x26e2e6a: call   1ee70d0 <GameCore::AI::BehaviorTree::StringTable::SetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int)@plt>
    0x26e2e6f: mov    eax,r15d
    0x26e2e72: add    rsp,0x20
    0x26e2e76: pop    rbx
    0x26e2e77: pop    r12
    0x26e2e79: pop    r14
    0x26e2e7b: pop    r15
    0x26e2e7d: pop    rbp
    0x26e2e7e: ret
    0x26e2e7f: mov    rbx,rax
    0x26e2e82: lea    rdi,[rsp+0x8]
    0x26e2e87: call   1f5bf60 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e2e8c: mov    rdi,rbx
    0x26e2e8f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26e2da0";
}
// XP2 pending 0x26e2ea0
uint GameCore::AI::BehaviorTree::Blackboard::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::TECH_LIST>(const String::Basic & tag, const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > * defaultValue) {
    /* XP2 assembly
    0x26e2ea0: push   rbp
    0x26e2ea1: push   r15
    0x26e2ea3: push   r14
    0x26e2ea5: push   r12
    0x26e2ea7: push   rbx
    0x26e2ea8: sub    rsp,0x20
    0x26e2eac: mov    r15,rdx
    0x26e2eaf: mov    rbp,rsi
    0x26e2eb2: mov    rbx,rdi
    0x26e2eb5: mov    rdi,rbp
    0x26e2eb8: call   1e86fd0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Hash() const@plt>
    0x26e2ebd: mov    r14d,eax
    0x26e2ec0: mov    r12,QWORD PTR [rbx+0x188]
    0x26e2ec7: mov    rdi,rbp
    0x26e2eca: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e2ecf: test   rax,rax
    0x26e2ed2: je     26e2f14
    0x26e2ed4: lea    rdi,[rbx+0x200]
    0x26e2edb: lea    rcx,[rsp+0x4]
    0x26e2ee0: mov    edx,0x1
    0x26e2ee5: mov    esi,r14d
    0x26e2ee8: call   1e68bd0 <GameCore::AI::BehaviorTree::StringTable::GetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int&)@plt>
    0x26e2eed: test   al,al
    0x26e2eef: je     26e2f14
    0x26e2ef1: test   r15,r15
    0x26e2ef4: je     26e2f0d
    0x26e2ef6: mov    esi,DWORD PTR [rsp+0x4]
    0x26e2efa: mov    rdi,r12
    0x26e2efd: call   1ef4350 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::operator[](int)@plt>
    0x26e2f02: mov    rdi,rax
    0x26e2f05: mov    rsi,r15
    0x26e2f08: call   1e76a70 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e2f0d: mov    r15d,DWORD PTR [rsp+0x4]
    0x26e2f12: jmp    26e2f75
    0x26e2f14: test   r15,r15
    0x26e2f17: je     26e2f29
    0x26e2f19: mov    rdi,r12
    0x26e2f1c: mov    rsi,r15
    0x26e2f1f: call   1e5b4e0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::emplace(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e2f24: mov    r15d,eax
    0x26e2f27: jmp    26e2f4e
    0x26e2f29: lea    r15,[rsp+0x8]
    0x26e2f2e: mov    rdi,r15
    0x26e2f31: call   1e77710 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26e2f36: mov    rdi,r12
    0x26e2f39: mov    rsi,r15
    0x26e2f3c: call   1e5b4e0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::emplace(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e2f41: mov    r15d,eax
    0x26e2f44: lea    rdi,[rsp+0x8]
    0x26e2f49: call   1e1f3c0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e2f4e: mov    rdi,rbp
    0x26e2f51: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e2f56: test   rax,rax
    0x26e2f59: je     26e2f75
    0x26e2f5b: add    rbx,0x200
    0x26e2f62: mov    edx,0x1
    0x26e2f67: mov    rdi,rbx
    0x26e2f6a: mov    esi,r14d
    0x26e2f6d: mov    ecx,r15d
    0x26e2f70: call   1ee70d0 <GameCore::AI::BehaviorTree::StringTable::SetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int)@plt>
    0x26e2f75: mov    eax,r15d
    0x26e2f78: add    rsp,0x20
    0x26e2f7c: pop    rbx
    0x26e2f7d: pop    r12
    0x26e2f7f: pop    r14
    0x26e2f81: pop    r15
    0x26e2f83: pop    rbp
    0x26e2f84: ret
    0x26e2f85: mov    rbx,rax
    0x26e2f88: lea    rdi,[rsp+0x8]
    0x26e2f8d: call   1e1f3c0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e2f92: mov    rdi,rbx
    0x26e2f95: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26e2ea0";
}
// XP2 pending 0x26e2fa0
uint GameCore::AI::BehaviorTree::Blackboard::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::BUILDING_LIST>(const String::Basic & tag, const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > * defaultValue) {
    /* XP2 assembly
    0x26e2fa0: push   rbp
    0x26e2fa1: push   r15
    0x26e2fa3: push   r14
    0x26e2fa5: push   r12
    0x26e2fa7: push   rbx
    0x26e2fa8: sub    rsp,0x20
    0x26e2fac: mov    r15,rdx
    0x26e2faf: mov    rbp,rsi
    0x26e2fb2: mov    rbx,rdi
    0x26e2fb5: mov    rdi,rbp
    0x26e2fb8: call   1e86fd0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Hash() const@plt>
    0x26e2fbd: mov    r14d,eax
    0x26e2fc0: mov    r12,QWORD PTR [rbx+0x190]
    0x26e2fc7: mov    rdi,rbp
    0x26e2fca: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e2fcf: test   rax,rax
    0x26e2fd2: je     26e3014
    0x26e2fd4: lea    rdi,[rbx+0x200]
    0x26e2fdb: lea    rcx,[rsp+0x4]
    0x26e2fe0: mov    edx,0x2
    0x26e2fe5: mov    esi,r14d
    0x26e2fe8: call   1e68bd0 <GameCore::AI::BehaviorTree::StringTable::GetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int&)@plt>
    0x26e2fed: test   al,al
    0x26e2fef: je     26e3014
    0x26e2ff1: test   r15,r15
    0x26e2ff4: je     26e300d
    0x26e2ff6: mov    esi,DWORD PTR [rsp+0x4]
    0x26e2ffa: mov    rdi,r12
    0x26e2ffd: call   1e92860 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::operator[](int)@plt>
    0x26e3002: mov    rdi,rax
    0x26e3005: mov    rsi,r15
    0x26e3008: call   1ef4ee0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e300d: mov    r15d,DWORD PTR [rsp+0x4]
    0x26e3012: jmp    26e3075
    0x26e3014: test   r15,r15
    0x26e3017: je     26e3029
    0x26e3019: mov    rdi,r12
    0x26e301c: mov    rsi,r15
    0x26e301f: call   1e6b660 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::emplace(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e3024: mov    r15d,eax
    0x26e3027: jmp    26e304e
    0x26e3029: lea    r15,[rsp+0x8]
    0x26e302e: mov    rdi,r15
    0x26e3031: call   1ed1230 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26e3036: mov    rdi,r12
    0x26e3039: mov    rsi,r15
    0x26e303c: call   1e6b660 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::emplace(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e3041: mov    r15d,eax
    0x26e3044: lea    rdi,[rsp+0x8]
    0x26e3049: call   1e331f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e304e: mov    rdi,rbp
    0x26e3051: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e3056: test   rax,rax
    0x26e3059: je     26e3075
    0x26e305b: add    rbx,0x200
    0x26e3062: mov    edx,0x2
    0x26e3067: mov    rdi,rbx
    0x26e306a: mov    esi,r14d
    0x26e306d: mov    ecx,r15d
    0x26e3070: call   1ee70d0 <GameCore::AI::BehaviorTree::StringTable::SetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int)@plt>
    0x26e3075: mov    eax,r15d
    0x26e3078: add    rsp,0x20
    0x26e307c: pop    rbx
    0x26e307d: pop    r12
    0x26e307f: pop    r14
    0x26e3081: pop    r15
    0x26e3083: pop    rbp
    0x26e3084: ret
    0x26e3085: mov    rbx,rax
    0x26e3088: lea    rdi,[rsp+0x8]
    0x26e308d: call   1e331f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e3092: mov    rdi,rbx
    0x26e3095: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26e2fa0";
}
// XP2 pending 0x26e30a0
uint GameCore::AI::BehaviorTree::Blackboard::Get<int, GameCore::AI::BehaviorTree::INT_DATA>(const String::Basic & tag, const int * defaultValue) {
    /* XP2 assembly
    0x26e30a0: push   rbp
    0x26e30a1: push   r15
    0x26e30a3: push   r14
    0x26e30a5: push   r12
    0x26e30a7: push   rbx
    0x26e30a8: sub    rsp,0x10
    0x26e30ac: mov    r15,rdx
    0x26e30af: mov    rbp,rsi
    0x26e30b2: mov    rbx,rdi
    0x26e30b5: mov    rdi,rbp
    0x26e30b8: call   1e86fd0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Hash() const@plt>
    0x26e30bd: mov    r14d,eax
    0x26e30c0: mov    r12,QWORD PTR [rbx+0x198]
    0x26e30c7: mov    rdi,rbp
    0x26e30ca: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e30cf: test   rax,rax
    0x26e30d2: je     26e310e
    0x26e30d4: lea    rdi,[rbx+0x200]
    0x26e30db: lea    rcx,[rsp+0x8]
    0x26e30e0: mov    edx,0x3
    0x26e30e5: mov    esi,r14d
    0x26e30e8: call   1e68bd0 <GameCore::AI::BehaviorTree::StringTable::GetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int&)@plt>
    0x26e30ed: test   al,al
    0x26e30ef: je     26e310e
    0x26e30f1: test   r15,r15
    0x26e30f4: je     26e3107
    0x26e30f6: mov    esi,DWORD PTR [rsp+0x8]
    0x26e30fa: mov    rdi,r12
    0x26e30fd: call   1f5a810 <GameCore::AI::BehaviorTree::BlackboardVector<int>::operator[](int)@plt>
    0x26e3102: mov    ecx,DWORD PTR [r15]
    0x26e3105: mov    DWORD PTR [rax],ecx
    0x26e3107: mov    r15d,DWORD PTR [rsp+0x8]
    0x26e310c: jmp    26e315a
    0x26e310e: test   r15,r15
    0x26e3111: je     26e311b
    0x26e3113: mov    rdi,r12
    0x26e3116: mov    rsi,r15
    0x26e3119: jmp    26e312b
    0x26e311b: mov    DWORD PTR [rsp+0xc],0x0
    0x26e3123: lea    rsi,[rsp+0xc]
    0x26e3128: mov    rdi,r12
    0x26e312b: call   1e18d30 <GameCore::AI::BehaviorTree::BlackboardVector<int>::emplace(int const&)@plt>
    0x26e3130: mov    r15d,eax
    0x26e3133: mov    rdi,rbp
    0x26e3136: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e313b: test   rax,rax
    0x26e313e: je     26e315a
    0x26e3140: add    rbx,0x200
    0x26e3147: mov    edx,0x3
    0x26e314c: mov    rdi,rbx
    0x26e314f: mov    esi,r14d
    0x26e3152: mov    ecx,r15d
    0x26e3155: call   1ee70d0 <GameCore::AI::BehaviorTree::StringTable::SetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int)@plt>
    0x26e315a: mov    eax,r15d
    0x26e315d: add    rsp,0x10
    0x26e3161: pop    rbx
    0x26e3162: pop    r12
    0x26e3164: pop    r14
    0x26e3166: pop    r15
    0x26e3168: pop    rbp
    0x26e3169: ret
    */
    throw "TODO: reconstruct 0x26e30a0";
}
// XP2 pending 0x26e3170
uint GameCore::AI::BehaviorTree::Blackboard::Get<FixedPointT<8>, GameCore::AI::BehaviorTree::FIXED_POINT_DATA>(const String::Basic & tag, const FixedPointT<8> * defaultValue) {
    /* XP2 assembly
    0x26e3170: push   rbp
    0x26e3171: push   r15
    0x26e3173: push   r14
    0x26e3175: push   r13
    0x26e3177: push   r12
    0x26e3179: push   rbx
    0x26e317a: sub    rsp,0x18
    0x26e317e: mov    r15,rdx
    0x26e3181: mov    rbp,rsi
    0x26e3184: mov    r13,rdi
    0x26e3187: mov    rdi,rbp
    0x26e318a: call   1e86fd0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Hash() const@plt>
    0x26e318f: mov    r14d,eax
    0x26e3192: mov    r12,QWORD PTR [r13+0x1c8]
    0x26e3199: mov    rdi,rbp
    0x26e319c: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e31a1: test   rax,rax
    0x26e31a4: je     26e31e5
    0x26e31a6: lea    rdi,[r13+0x200]
    0x26e31ad: lea    rcx,[rsp+0xc]
    0x26e31b2: mov    edx,0x9
    0x26e31b7: mov    esi,r14d
    0x26e31ba: call   1e68bd0 <GameCore::AI::BehaviorTree::StringTable::GetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int&)@plt>
    0x26e31bf: test   al,al
    0x26e31c1: je     26e31e5
    0x26e31c3: test   r15,r15
    0x26e31c6: je     26e31df
    0x26e31c8: mov    esi,DWORD PTR [rsp+0xc]
    0x26e31cc: mov    rdi,r12
    0x26e31cf: call   1e2bc70 <GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> >::operator[](int)@plt>
    0x26e31d4: mov    rdi,rax
    0x26e31d7: mov    rsi,r15
    0x26e31da: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x26e31df: mov    ebx,DWORD PTR [rsp+0xc]
    0x26e31e3: jmp    26e3232
    0x26e31e5: test   r15,r15
    0x26e31e8: je     26e31f2
    0x26e31ea: mov    rdi,r12
    0x26e31ed: mov    rsi,r15
    0x26e31f0: jmp    26e3205
    0x26e31f2: lea    rbx,[rsp+0x10]
    0x26e31f7: mov    rdi,rbx
    0x26e31fa: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x26e31ff: mov    rdi,r12
    0x26e3202: mov    rsi,rbx
    0x26e3205: call   1f189e0 <GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8u> >::emplace(FixedPointT<8u> const&)@plt>
    0x26e320a: mov    ebx,eax
    0x26e320c: mov    rdi,rbp
    0x26e320f: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e3214: test   rax,rax
    0x26e3217: je     26e3232
    0x26e3219: add    r13,0x200
    0x26e3220: mov    edx,0x9
    0x26e3225: mov    rdi,r13
    0x26e3228: mov    esi,r14d
    0x26e322b: mov    ecx,ebx
    0x26e322d: call   1ee70d0 <GameCore::AI::BehaviorTree::StringTable::SetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int)@plt>
    0x26e3232: mov    eax,ebx
    0x26e3234: add    rsp,0x18
    0x26e3238: pop    rbx
    0x26e3239: pop    r12
    0x26e323b: pop    r13
    0x26e323d: pop    r14
    0x26e323f: pop    r15
    0x26e3241: pop    rbp
    0x26e3242: ret
    */
    throw "TODO: reconstruct 0x26e3170";
}
// XP2 pending 0x26e3250
uint GameCore::AI::BehaviorTree::Blackboard::Get<bool, GameCore::AI::BehaviorTree::BOOL_DATA>(const String::Basic & tag, const bool * defaultValue) {
    /* XP2 assembly
    0x26e3250: push   rbp
    0x26e3251: push   r15
    0x26e3253: push   r14
    0x26e3255: push   r12
    0x26e3257: push   rbx
    0x26e3258: sub    rsp,0x10
    0x26e325c: mov    r15,rdx
    0x26e325f: mov    rbp,rsi
    0x26e3262: mov    rbx,rdi
    0x26e3265: mov    rdi,rbp
    0x26e3268: call   1e86fd0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Hash() const@plt>
    0x26e326d: mov    r14d,eax
    0x26e3270: mov    r12,QWORD PTR [rbx+0x1a0]
    0x26e3277: mov    rdi,rbp
    0x26e327a: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e327f: test   rax,rax
    0x26e3282: je     26e32be
    0x26e3284: lea    rdi,[rbx+0x200]
    0x26e328b: lea    rcx,[rsp+0xc]
    0x26e3290: mov    edx,0x4
    0x26e3295: mov    esi,r14d
    0x26e3298: call   1e68bd0 <GameCore::AI::BehaviorTree::StringTable::GetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int&)@plt>
    0x26e329d: test   al,al
    0x26e329f: je     26e32be
    0x26e32a1: test   r15,r15
    0x26e32a4: je     26e32b7
    0x26e32a6: mov    esi,DWORD PTR [rsp+0xc]
    0x26e32aa: mov    rdi,r12
    0x26e32ad: call   1f55860 <GameCore::AI::BehaviorTree::BlackboardVector<bool>::operator[](int)@plt>
    0x26e32b2: mov    cl,BYTE PTR [r15]
    0x26e32b5: mov    BYTE PTR [rax],cl
    0x26e32b7: mov    r15d,DWORD PTR [rsp+0xc]
    0x26e32bc: jmp    26e3307
    0x26e32be: test   r15,r15
    0x26e32c1: je     26e32cb
    0x26e32c3: mov    rdi,r12
    0x26e32c6: mov    rsi,r15
    0x26e32c9: jmp    26e32d8
    0x26e32cb: mov    BYTE PTR [rsp+0xb],0x0
    0x26e32d0: lea    rsi,[rsp+0xb]
    0x26e32d5: mov    rdi,r12
    0x26e32d8: call   1f7f320 <GameCore::AI::BehaviorTree::BlackboardVector<bool>::emplace(bool const&)@plt>
    0x26e32dd: mov    r15d,eax
    0x26e32e0: mov    rdi,rbp
    0x26e32e3: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e32e8: test   rax,rax
    0x26e32eb: je     26e3307
    0x26e32ed: add    rbx,0x200
    0x26e32f4: mov    edx,0x4
    0x26e32f9: mov    rdi,rbx
    0x26e32fc: mov    esi,r14d
    0x26e32ff: mov    ecx,r15d
    0x26e3302: call   1ee70d0 <GameCore::AI::BehaviorTree::StringTable::SetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int)@plt>
    0x26e3307: mov    eax,r15d
    0x26e330a: add    rsp,0x10
    0x26e330e: pop    rbx
    0x26e330f: pop    r12
    0x26e3311: pop    r14
    0x26e3313: pop    r15
    0x26e3315: pop    rbp
    0x26e3316: ret
    */
    throw "TODO: reconstruct 0x26e3250";
}
// XP2 pending 0x26e3320
uint GameCore::AI::BehaviorTree::Blackboard::Get<GameCore::PlotCoord, GameCore::AI::BehaviorTree::MAP_POINT_DATA>(const String::Basic & tag, const GameCore::PlotCoord * defaultValue) {
    /* XP2 assembly
    0x26e3320: push   rbp
    0x26e3321: push   r15
    0x26e3323: push   r14
    0x26e3325: push   r13
    0x26e3327: push   r12
    0x26e3329: push   rbx
    0x26e332a: sub    rsp,0x18
    0x26e332e: mov    r15,rdx
    0x26e3331: mov    rbp,rsi
    0x26e3334: mov    r13,rdi
    0x26e3337: mov    rdi,rbp
    0x26e333a: call   1e86fd0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Hash() const@plt>
    0x26e333f: mov    r14d,eax
    0x26e3342: mov    r12,QWORD PTR [r13+0x1a8]
    0x26e3349: mov    rdi,rbp
    0x26e334c: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e3351: test   rax,rax
    0x26e3354: je     26e3390
    0x26e3356: lea    rdi,[r13+0x200]
    0x26e335d: lea    rcx,[rsp+0xc]
    0x26e3362: mov    edx,0x5
    0x26e3367: mov    esi,r14d
    0x26e336a: call   1e68bd0 <GameCore::AI::BehaviorTree::StringTable::GetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int&)@plt>
    0x26e336f: test   al,al
    0x26e3371: je     26e3390
    0x26e3373: test   r15,r15
    0x26e3376: je     26e338a
    0x26e3378: mov    esi,DWORD PTR [rsp+0xc]
    0x26e337c: mov    rdi,r12
    0x26e337f: call   1fb5730 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::operator[](int)@plt>
    0x26e3384: mov    rcx,QWORD PTR [r15]
    0x26e3387: mov    QWORD PTR [rax],rcx
    0x26e338a: mov    ebx,DWORD PTR [rsp+0xc]
    0x26e338e: jmp    26e33dd
    0x26e3390: test   r15,r15
    0x26e3393: je     26e339d
    0x26e3395: mov    rdi,r12
    0x26e3398: mov    rsi,r15
    0x26e339b: jmp    26e33b0
    0x26e339d: lea    rbx,[rsp+0x10]
    0x26e33a2: mov    rdi,rbx
    0x26e33a5: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26e33aa: mov    rdi,r12
    0x26e33ad: mov    rsi,rbx
    0x26e33b0: call   1f56610 <GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>::emplace(GameCore::PlotCoord const&)@plt>
    0x26e33b5: mov    ebx,eax
    0x26e33b7: mov    rdi,rbp
    0x26e33ba: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e33bf: test   rax,rax
    0x26e33c2: je     26e33dd
    0x26e33c4: add    r13,0x200
    0x26e33cb: mov    edx,0x5
    0x26e33d0: mov    rdi,r13
    0x26e33d3: mov    esi,r14d
    0x26e33d6: mov    ecx,ebx
    0x26e33d8: call   1ee70d0 <GameCore::AI::BehaviorTree::StringTable::SetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int)@plt>
    0x26e33dd: mov    eax,ebx
    0x26e33df: add    rsp,0x18
    0x26e33e3: pop    rbx
    0x26e33e4: pop    r12
    0x26e33e6: pop    r13
    0x26e33e8: pop    r14
    0x26e33ea: pop    r15
    0x26e33ec: pop    rbp
    0x26e33ed: ret
    */
    throw "TODO: reconstruct 0x26e3320";
}
// XP2 pending 0x26e33f0
uint GameCore::AI::BehaviorTree::Blackboard::Get<String::BasicT<String::BasicStringAlloc, ASCII>, GameCore::AI::BehaviorTree::STRING_DATA>(const String::Basic & tag, const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> * defaultValue) {
    /* XP2 assembly
    0x26e33f0: push   rbp
    0x26e33f1: push   r15
    0x26e33f3: push   r14
    0x26e33f5: push   r12
    0x26e33f7: push   rbx
    0x26e33f8: sub    rsp,0x10
    0x26e33fc: mov    r15,rdx
    0x26e33ff: mov    rbp,rsi
    0x26e3402: mov    rbx,rdi
    0x26e3405: mov    rdi,rbp
    0x26e3408: call   1e86fd0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Hash() const@plt>
    0x26e340d: mov    r14d,eax
    0x26e3410: mov    r12,QWORD PTR [rbx+0x1b0]
    0x26e3417: mov    rdi,rbp
    0x26e341a: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e341f: test   rax,rax
    0x26e3422: je     26e3464
    0x26e3424: lea    rdi,[rbx+0x200]
    0x26e342b: lea    rcx,[rsp+0x4]
    0x26e3430: mov    edx,0x6
    0x26e3435: mov    esi,r14d
    0x26e3438: call   1e68bd0 <GameCore::AI::BehaviorTree::StringTable::GetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int&)@plt>
    0x26e343d: test   al,al
    0x26e343f: je     26e3464
    0x26e3441: test   r15,r15
    0x26e3444: je     26e345d
    0x26e3446: mov    esi,DWORD PTR [rsp+0x4]
    0x26e344a: mov    rdi,r12
    0x26e344d: call   1f17370 <GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator[](int)@plt>
    0x26e3452: mov    rdi,rax
    0x26e3455: mov    rsi,r15
    0x26e3458: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26e345d: mov    r15d,DWORD PTR [rsp+0x4]
    0x26e3462: jmp    26e34c5
    0x26e3464: test   r15,r15
    0x26e3467: je     26e3479
    0x26e3469: mov    rdi,r12
    0x26e346c: mov    rsi,r15
    0x26e346f: call   1e64c70 <GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::emplace(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26e3474: mov    r15d,eax
    0x26e3477: jmp    26e349e
    0x26e3479: lea    r15,[rsp+0x8]
    0x26e347e: mov    rdi,r15
    0x26e3481: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x26e3486: mov    rdi,r12
    0x26e3489: mov    rsi,r15
    0x26e348c: call   1e64c70 <GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::emplace(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26e3491: mov    r15d,eax
    0x26e3494: lea    rdi,[rsp+0x8]
    0x26e3499: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26e349e: mov    rdi,rbp
    0x26e34a1: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e34a6: test   rax,rax
    0x26e34a9: je     26e34c5
    0x26e34ab: add    rbx,0x200
    0x26e34b2: mov    edx,0x6
    0x26e34b7: mov    rdi,rbx
    0x26e34ba: mov    esi,r14d
    0x26e34bd: mov    ecx,r15d
    0x26e34c0: call   1ee70d0 <GameCore::AI::BehaviorTree::StringTable::SetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int)@plt>
    0x26e34c5: mov    eax,r15d
    0x26e34c8: add    rsp,0x10
    0x26e34cc: pop    rbx
    0x26e34cd: pop    r12
    0x26e34cf: pop    r14
    0x26e34d1: pop    r15
    0x26e34d3: pop    rbp
    0x26e34d4: ret
    0x26e34d5: mov    rbx,rax
    0x26e34d8: lea    rdi,[rsp+0x8]
    0x26e34dd: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26e34e2: mov    rdi,rbx
    0x26e34e5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26e33f0";
}
// XP2 pending 0x26e34f0
uint GameCore::AI::BehaviorTree::Blackboard::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::IMPROVEMENT_LIST>(const String::Basic & tag, const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > * defaultValue) {
    /* XP2 assembly
    0x26e34f0: push   rbp
    0x26e34f1: push   r15
    0x26e34f3: push   r14
    0x26e34f5: push   r12
    0x26e34f7: push   rbx
    0x26e34f8: sub    rsp,0x20
    0x26e34fc: mov    r15,rdx
    0x26e34ff: mov    rbp,rsi
    0x26e3502: mov    rbx,rdi
    0x26e3505: mov    rdi,rbp
    0x26e3508: call   1e86fd0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Hash() const@plt>
    0x26e350d: mov    r14d,eax
    0x26e3510: mov    r12,QWORD PTR [rbx+0x1b8]
    0x26e3517: mov    rdi,rbp
    0x26e351a: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e351f: test   rax,rax
    0x26e3522: je     26e3564
    0x26e3524: lea    rdi,[rbx+0x200]
    0x26e352b: lea    rcx,[rsp+0x4]
    0x26e3530: mov    edx,0x7
    0x26e3535: mov    esi,r14d
    0x26e3538: call   1e68bd0 <GameCore::AI::BehaviorTree::StringTable::GetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int&)@plt>
    0x26e353d: test   al,al
    0x26e353f: je     26e3564
    0x26e3541: test   r15,r15
    0x26e3544: je     26e355d
    0x26e3546: mov    esi,DWORD PTR [rsp+0x4]
    0x26e354a: mov    rdi,r12
    0x26e354d: call   1f39760 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::operator[](int)@plt>
    0x26e3552: mov    rdi,rax
    0x26e3555: mov    rsi,r15
    0x26e3558: call   1e7a030 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e355d: mov    r15d,DWORD PTR [rsp+0x4]
    0x26e3562: jmp    26e35c5
    0x26e3564: test   r15,r15
    0x26e3567: je     26e3579
    0x26e3569: mov    rdi,r12
    0x26e356c: mov    rsi,r15
    0x26e356f: call   1f8c900 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::emplace(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e3574: mov    r15d,eax
    0x26e3577: jmp    26e359e
    0x26e3579: lea    r15,[rsp+0x8]
    0x26e357e: mov    rdi,r15
    0x26e3581: call   1f0b500 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26e3586: mov    rdi,r12
    0x26e3589: mov    rsi,r15
    0x26e358c: call   1f8c900 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::emplace(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e3591: mov    r15d,eax
    0x26e3594: lea    rdi,[rsp+0x8]
    0x26e3599: call   1f64a20 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e359e: mov    rdi,rbp
    0x26e35a1: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e35a6: test   rax,rax
    0x26e35a9: je     26e35c5
    0x26e35ab: add    rbx,0x200
    0x26e35b2: mov    edx,0x7
    0x26e35b7: mov    rdi,rbx
    0x26e35ba: mov    esi,r14d
    0x26e35bd: mov    ecx,r15d
    0x26e35c0: call   1ee70d0 <GameCore::AI::BehaviorTree::StringTable::SetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int)@plt>
    0x26e35c5: mov    eax,r15d
    0x26e35c8: add    rsp,0x20
    0x26e35cc: pop    rbx
    0x26e35cd: pop    r12
    0x26e35cf: pop    r14
    0x26e35d1: pop    r15
    0x26e35d3: pop    rbp
    0x26e35d4: ret
    0x26e35d5: mov    rbx,rax
    0x26e35d8: lea    rdi,[rsp+0x8]
    0x26e35dd: call   1f64a20 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e35e2: mov    rdi,rbx
    0x26e35e5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26e34f0";
}
// XP2 pending 0x26e35f0
uint GameCore::AI::BehaviorTree::Blackboard::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::DISTRICT_LIST>(const String::Basic & tag, const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > * defaultValue) {
    /* XP2 assembly
    0x26e35f0: push   rbp
    0x26e35f1: push   r15
    0x26e35f3: push   r14
    0x26e35f5: push   r12
    0x26e35f7: push   rbx
    0x26e35f8: sub    rsp,0x20
    0x26e35fc: mov    r15,rdx
    0x26e35ff: mov    rbp,rsi
    0x26e3602: mov    rbx,rdi
    0x26e3605: mov    rdi,rbp
    0x26e3608: call   1e86fd0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Hash() const@plt>
    0x26e360d: mov    r14d,eax
    0x26e3610: mov    r12,QWORD PTR [rbx+0x1d0]
    0x26e3617: mov    rdi,rbp
    0x26e361a: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e361f: test   rax,rax
    0x26e3622: je     26e3664
    0x26e3624: lea    rdi,[rbx+0x200]
    0x26e362b: lea    rcx,[rsp+0x4]
    0x26e3630: mov    edx,0xa
    0x26e3635: mov    esi,r14d
    0x26e3638: call   1e68bd0 <GameCore::AI::BehaviorTree::StringTable::GetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int&)@plt>
    0x26e363d: test   al,al
    0x26e363f: je     26e3664
    0x26e3641: test   r15,r15
    0x26e3644: je     26e365d
    0x26e3646: mov    esi,DWORD PTR [rsp+0x4]
    0x26e364a: mov    rdi,r12
    0x26e364d: call   1e09a60 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::operator[](int)@plt>
    0x26e3652: mov    rdi,rax
    0x26e3655: mov    rsi,r15
    0x26e3658: call   1ead670 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e365d: mov    r15d,DWORD PTR [rsp+0x4]
    0x26e3662: jmp    26e36c5
    0x26e3664: test   r15,r15
    0x26e3667: je     26e3679
    0x26e3669: mov    rdi,r12
    0x26e366c: mov    rsi,r15
    0x26e366f: call   1efe2c0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::emplace(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e3674: mov    r15d,eax
    0x26e3677: jmp    26e369e
    0x26e3679: lea    r15,[rsp+0x8]
    0x26e367e: mov    rdi,r15
    0x26e3681: call   1ea1f90 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26e3686: mov    rdi,r12
    0x26e3689: mov    rsi,r15
    0x26e368c: call   1efe2c0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::emplace(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e3691: mov    r15d,eax
    0x26e3694: lea    rdi,[rsp+0x8]
    0x26e3699: call   1f26ce0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e369e: mov    rdi,rbp
    0x26e36a1: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e36a6: test   rax,rax
    0x26e36a9: je     26e36c5
    0x26e36ab: add    rbx,0x200
    0x26e36b2: mov    edx,0xa
    0x26e36b7: mov    rdi,rbx
    0x26e36ba: mov    esi,r14d
    0x26e36bd: mov    ecx,r15d
    0x26e36c0: call   1ee70d0 <GameCore::AI::BehaviorTree::StringTable::SetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int)@plt>
    0x26e36c5: mov    eax,r15d
    0x26e36c8: add    rsp,0x20
    0x26e36cc: pop    rbx
    0x26e36cd: pop    r12
    0x26e36cf: pop    r14
    0x26e36d1: pop    r15
    0x26e36d3: pop    rbp
    0x26e36d4: ret
    0x26e36d5: mov    rbx,rax
    0x26e36d8: lea    rdi,[rsp+0x8]
    0x26e36dd: call   1f26ce0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e36e2: mov    rdi,rbx
    0x26e36e5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26e35f0";
}
// XP2 pending 0x26e36f0
uint GameCore::AI::BehaviorTree::Blackboard::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::CIVICS_LIST>(const String::Basic & tag, const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > * defaultValue) {
    /* XP2 assembly
    0x26e36f0: push   rbp
    0x26e36f1: push   r15
    0x26e36f3: push   r14
    0x26e36f5: push   r12
    0x26e36f7: push   rbx
    0x26e36f8: sub    rsp,0x20
    0x26e36fc: mov    r15,rdx
    0x26e36ff: mov    rbp,rsi
    0x26e3702: mov    rbx,rdi
    0x26e3705: mov    rdi,rbp
    0x26e3708: call   1e86fd0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Hash() const@plt>
    0x26e370d: mov    r14d,eax
    0x26e3710: mov    r12,QWORD PTR [rbx+0x1d8]
    0x26e3717: mov    rdi,rbp
    0x26e371a: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e371f: test   rax,rax
    0x26e3722: je     26e3764
    0x26e3724: lea    rdi,[rbx+0x200]
    0x26e372b: lea    rcx,[rsp+0x4]
    0x26e3730: mov    edx,0xb
    0x26e3735: mov    esi,r14d
    0x26e3738: call   1e68bd0 <GameCore::AI::BehaviorTree::StringTable::GetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int&)@plt>
    0x26e373d: test   al,al
    0x26e373f: je     26e3764
    0x26e3741: test   r15,r15
    0x26e3744: je     26e375d
    0x26e3746: mov    esi,DWORD PTR [rsp+0x4]
    0x26e374a: mov    rdi,r12
    0x26e374d: call   1e5ea20 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::operator[](int)@plt>
    0x26e3752: mov    rdi,rax
    0x26e3755: mov    rsi,r15
    0x26e3758: call   1f40f00 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e375d: mov    r15d,DWORD PTR [rsp+0x4]
    0x26e3762: jmp    26e37c5
    0x26e3764: test   r15,r15
    0x26e3767: je     26e3779
    0x26e3769: mov    rdi,r12
    0x26e376c: mov    rsi,r15
    0x26e376f: call   1ed37f0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::emplace(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e3774: mov    r15d,eax
    0x26e3777: jmp    26e379e
    0x26e3779: lea    r15,[rsp+0x8]
    0x26e377e: mov    rdi,r15
    0x26e3781: call   1fb4bf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26e3786: mov    rdi,r12
    0x26e3789: mov    rsi,r15
    0x26e378c: call   1ed37f0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::emplace(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e3791: mov    r15d,eax
    0x26e3794: lea    rdi,[rsp+0x8]
    0x26e3799: call   1f288c0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e379e: mov    rdi,rbp
    0x26e37a1: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e37a6: test   rax,rax
    0x26e37a9: je     26e37c5
    0x26e37ab: add    rbx,0x200
    0x26e37b2: mov    edx,0xb
    0x26e37b7: mov    rdi,rbx
    0x26e37ba: mov    esi,r14d
    0x26e37bd: mov    ecx,r15d
    0x26e37c0: call   1ee70d0 <GameCore::AI::BehaviorTree::StringTable::SetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int)@plt>
    0x26e37c5: mov    eax,r15d
    0x26e37c8: add    rsp,0x20
    0x26e37cc: pop    rbx
    0x26e37cd: pop    r12
    0x26e37cf: pop    r14
    0x26e37d1: pop    r15
    0x26e37d3: pop    rbp
    0x26e37d4: ret
    0x26e37d5: mov    rbx,rax
    0x26e37d8: lea    rdi,[rsp+0x8]
    0x26e37dd: call   1f288c0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e37e2: mov    rdi,rbx
    0x26e37e5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26e36f0";
}
// XP2 pending 0x26e37f0
uint GameCore::AI::BehaviorTree::Blackboard::Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::ID_LIST>(const String::Basic & tag, const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > * defaultValue) {
    /* XP2 assembly
    0x26e37f0: push   rbp
    0x26e37f1: push   r15
    0x26e37f3: push   r14
    0x26e37f5: push   r12
    0x26e37f7: push   rbx
    0x26e37f8: sub    rsp,0x20
    0x26e37fc: mov    r15,rdx
    0x26e37ff: mov    rbp,rsi
    0x26e3802: mov    rbx,rdi
    0x26e3805: mov    rdi,rbp
    0x26e3808: call   1e86fd0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Hash() const@plt>
    0x26e380d: mov    r14d,eax
    0x26e3810: mov    r12,QWORD PTR [rbx+0x1c0]
    0x26e3817: mov    rdi,rbp
    0x26e381a: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e381f: test   rax,rax
    0x26e3822: je     26e3864
    0x26e3824: lea    rdi,[rbx+0x200]
    0x26e382b: lea    rcx,[rsp+0x4]
    0x26e3830: mov    edx,0x8
    0x26e3835: mov    esi,r14d
    0x26e3838: call   1e68bd0 <GameCore::AI::BehaviorTree::StringTable::GetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int&)@plt>
    0x26e383d: test   al,al
    0x26e383f: je     26e3864
    0x26e3841: test   r15,r15
    0x26e3844: je     26e385d
    0x26e3846: mov    esi,DWORD PTR [rsp+0x4]
    0x26e384a: mov    rdi,r12
    0x26e384d: call   1ecb290 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::operator[](int)@plt>
    0x26e3852: mov    rdi,rax
    0x26e3855: mov    rsi,r15
    0x26e3858: call   1e1d490 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e385d: mov    r15d,DWORD PTR [rsp+0x4]
    0x26e3862: jmp    26e38c5
    0x26e3864: test   r15,r15
    0x26e3867: je     26e3879
    0x26e3869: mov    rdi,r12
    0x26e386c: mov    rsi,r15
    0x26e386f: call   1f686f0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::emplace(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e3874: mov    r15d,eax
    0x26e3877: jmp    26e389e
    0x26e3879: lea    r15,[rsp+0x8]
    0x26e387e: mov    rdi,r15
    0x26e3881: call   1eab7b0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26e3886: mov    rdi,r12
    0x26e3889: mov    rsi,r15
    0x26e388c: call   1f686f0 <GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::emplace(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e3891: mov    r15d,eax
    0x26e3894: lea    rdi,[rsp+0x8]
    0x26e3899: call   1e277f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e389e: mov    rdi,rbp
    0x26e38a1: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x26e38a6: test   rax,rax
    0x26e38a9: je     26e38c5
    0x26e38ab: add    rbx,0x200
    0x26e38b2: mov    edx,0x8
    0x26e38b7: mov    rdi,rbx
    0x26e38ba: mov    esi,r14d
    0x26e38bd: mov    ecx,r15d
    0x26e38c0: call   1ee70d0 <GameCore::AI::BehaviorTree::StringTable::SetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int)@plt>
    0x26e38c5: mov    eax,r15d
    0x26e38c8: add    rsp,0x20
    0x26e38cc: pop    rbx
    0x26e38cd: pop    r12
    0x26e38cf: pop    r14
    0x26e38d1: pop    r15
    0x26e38d3: pop    rbp
    0x26e38d4: ret
    0x26e38d5: mov    rbx,rax
    0x26e38d8: lea    rdi,[rsp+0x8]
    0x26e38dd: call   1e277f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e38e2: mov    rdi,rbx
    0x26e38e5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26e37f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::Blackboard::JobHolder
// XP2 pending 0x26c5190
GameCore::AI::BehaviorTree::Blackboard::JobHolder::JobHolder() {
    /* XP2 assembly
    0x26c5190: mov    QWORD PTR [rdi+0x8],0x0
    0x26c5198: ret
    */
    throw "TODO: reconstruct 0x26c5190";
}
// XP2 pending 0x26c48b0
GameCore::AI::BehaviorTree::Blackboard::JobHolder::~JobHolder() {
    /* XP2 assembly
    0x26c48b0: ret
    */
    throw "TODO: reconstruct 0x26c48b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::DataEntry
// XP2 pending 0x26c6bd0
GameCore::AI::BehaviorTree::DataEntry::DataEntry() {
    /* XP2 assembly
    0x26c6bd0: pcmpeqd xmm0,xmm0
    0x26c6bd4: movdqu XMMWORD PTR [rdi+0x20],xmm0
    0x26c6bd9: movdqu XMMWORD PTR [rdi+0x10],xmm0
    0x26c6bde: movdqu XMMWORD PTR [rdi],xmm0
    0x26c6be2: mov    DWORD PTR [rdi+0x30],0xffffffff
    0x26c6be9: ret
    */
    throw "TODO: reconstruct 0x26c6bd0";
}
// XP2 pending 0x26c4b00
GameCore::AI::BehaviorTree::DataEntry::DataEntry(uint stringHash) {
    /* XP2 assembly
    0x26c4b00: mov    DWORD PTR [rdi],esi
    0x26c4b02: pcmpeqd xmm0,xmm0
    0x26c4b06: movdqu XMMWORD PTR [rdi+0x24],xmm0
    0x26c4b0b: movdqu XMMWORD PTR [rdi+0x14],xmm0
    0x26c4b10: movdqu XMMWORD PTR [rdi+0x4],xmm0
    0x26c4b15: ret
    */
    throw "TODO: reconstruct 0x26c4b00";
}
// XP2 pending 0x26c3790
void GameCore::AI::BehaviorTree::DataEntry::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26c3790: push   r15
    0x26c3792: push   r14
    0x26c3794: push   r12
    0x26c3796: push   rbx
    0x26c3797: sub    rsp,0x18
    0x26c379b: mov    r14,rsi
    0x26c379e: mov    r12,rdi
    0x26c37a1: lea    rsi,[rsp+0x14]
    0x26c37a6: mov    rdi,r14
    0x26c37a9: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x26c37ae: mov    rdi,r14
    0x26c37b1: mov    rsi,r12
    0x26c37b4: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x26c37b9: lea    rsi,[rsp+0xc]
    0x26c37be: mov    rdi,r14
    0x26c37c1: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26c37c6: cmp    DWORD PTR [rsp+0xc],0x0
    0x26c37cb: jle    26c380a
    0x26c37cd: add    r12,0x4
    0x26c37d1: xor    ebx,ebx
    0x26c37d3: lea    r15,[rsp+0x10]
    0x26c37d8: nop    DWORD PTR [rax+rax*1+0x0]
    0x26c37e0: mov    rdi,r14
    0x26c37e3: cmp    rbx,0xb
    0x26c37e7: ja     26c37f0
    0x26c37e9: mov    rsi,r12
    0x26c37ec: jmp    26c37f3
    0x26c37ee: xchg   ax,ax
    0x26c37f0: mov    rsi,r15
    0x26c37f3: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26c37f8: add    rbx,0x1
    0x26c37fc: movsxd rax,DWORD PTR [rsp+0xc]
    0x26c3801: add    r12,0x4
    0x26c3805: cmp    rbx,rax
    0x26c3808: jl     26c37e0
    0x26c380a: add    rsp,0x18
    0x26c380e: pop    rbx
    0x26c380f: pop    r12
    0x26c3811: pop    r14
    0x26c3813: pop    r15
    0x26c3815: ret
    */
    throw "TODO: reconstruct 0x26c3790";
}
// XP2 pending 0x26c3700
void GameCore::AI::BehaviorTree::DataEntry::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26c3700: push   r15
    0x26c3702: push   r14
    0x26c3704: push   rbx
    0x26c3705: sub    rsp,0x10
    0x26c3709: mov    r14,rsi
    0x26c370c: mov    r15,rdi
    0x26c370f: mov    DWORD PTR [rsp+0xc],0x1
    0x26c3717: lea    rsi,[rsp+0xc]
    0x26c371c: mov    rdi,r14
    0x26c371f: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26c3724: mov    rdi,r14
    0x26c3727: mov    rsi,r15
    0x26c372a: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26c372f: mov    DWORD PTR [rsp+0x8],0xc
    0x26c3737: lea    rsi,[rsp+0x8]
    0x26c373c: mov    rdi,r14
    0x26c373f: call   1e3bfd0 <Serialization::OStream& Serialization::OStream::operator<< <GameCore::AI::BehaviorTree::DataTypes>(GameCore::AI::BehaviorTree::DataTypes const&)@plt>
    0x26c3744: add    r15,0x4
    0x26c3748: mov    ebx,0xc
    0x26c374d: nop    DWORD PTR [rax]
    0x26c3750: mov    rdi,r14
    0x26c3753: mov    rsi,r15
    0x26c3756: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26c375b: add    r15,0x4
    0x26c375f: add    rbx,0xffffffffffffffff
    0x26c3763: jne    26c3750
    0x26c3765: add    rsp,0x10
    0x26c3769: pop    rbx
    0x26c376a: pop    r14
    0x26c376c: pop    r15
    0x26c376e: ret
    */
    throw "TODO: reconstruct 0x26c3700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::StringTable
// XP2 pending 0x26c4e50
GameCore::AI::BehaviorTree::StringTable::~StringTable() {
    /* XP2 assembly
    0x26c4e50: jmp    1e59e90 <Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x26c4e50";
}
// XP2 pending 0x26e75f0
GameCore::AI::BehaviorTree::StringTable & GameCore::AI::BehaviorTree::StringTable::operator=(const GameCore::AI::BehaviorTree::StringTable &) {
    /* XP2 assembly
    0x26e75f0: push   rbx
    0x26e75f1: mov    rbx,rdi
    0x26e75f4: call   1eed340 <Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e75f9: mov    rax,rbx
    0x26e75fc: pop    rbx
    0x26e75fd: ret
    */
    throw "TODO: reconstruct 0x26e75f0";
}
// XP2 pending 0x26c42b0
GameCore::AI::BehaviorTree::StringTable::StringTable() {
    /* XP2 assembly
    0x26c42b0: jmp    1e98b60 <Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    throw "TODO: reconstruct 0x26c42b0";
}
// XP2 pending 0x26c42c0
bool GameCore::AI::BehaviorTree::StringTable::GetIndex(uint stringHash, GameCore::AI::BehaviorTree::DataTypes dataType, unsigned int & index) {
    /* XP2 assembly
    0x26c42c0: push   rbp
    0x26c42c1: push   r15
    0x26c42c3: push   r14
    0x26c42c5: push   rbx
    0x26c42c6: sub    rsp,0x48
    0x26c42ca: mov    r14,rcx
    0x26c42cd: mov    r15d,edx
    0x26c42d0: mov    rbx,rdi
    0x26c42d3: mov    DWORD PTR [rsp+0xc],esi
    0x26c42d7: call   1eca580 <Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26c42dc: mov    rbp,rax
    0x26c42df: mov    rdi,rbx
    0x26c42e2: call   1f29920 <Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26c42e7: lea    rdx,[rsp+0xc]
    0x26c42ec: mov    rdi,rbp
    0x26c42ef: mov    rsi,rax
    0x26c42f2: call   26c4350 <GameCore::AI::BehaviorTree::DataEntry* eastl::find_if<GameCore::AI::BehaviorTree::DataEntry*, GameCore::AI::BehaviorTree::StringTable::GetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int&)::$_0>(GameCore::AI::BehaviorTree::DataEntry*, GameCore::AI::BehaviorTree::DataEntry*, GameCore::AI::BehaviorTree::StringTable::GetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int&)::$_0)>
    0x26c42f7: mov    rbp,rax
    0x26c42fa: mov    rdi,rbx
    0x26c42fd: call   1f29920 <Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26c4302: cmp    rbp,rax
    0x26c4305: je     26c431a
    0x26c4307: movsxd rax,r15d
    0x26c430a: mov    eax,DWORD PTR [rbp+rax*4+0x4]
    0x26c430e: cmp    eax,0xffffffff
    0x26c4311: je     26c4336
    0x26c4313: mov    DWORD PTR [r14],eax
    0x26c4316: mov    al,0x1
    0x26c4318: jmp    26c4338
    0x26c431a: mov    esi,DWORD PTR [rsp+0xc]
    0x26c431e: lea    rbp,[rsp+0x10]
    0x26c4323: mov    rdi,rbp
    0x26c4326: call   1ec2a60 <GameCore::AI::BehaviorTree::DataEntry::DataEntry(unsigned int)@plt>
    0x26c432b: mov    rdi,rbx
    0x26c432e: mov    rsi,rbp
    0x26c4331: call   1f86760 <Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::DataEntry&&)@plt>
    0x26c4336: xor    eax,eax
    0x26c4338: add    rsp,0x48
    0x26c433c: pop    rbx
    0x26c433d: pop    r14
    0x26c433f: pop    r15
    0x26c4341: pop    rbp
    0x26c4342: ret
    */
    throw "TODO: reconstruct 0x26c42c0";
}
// XP2 pending 0x26c43b0
void GameCore::AI::BehaviorTree::StringTable::SetIndex(uint stringHash, GameCore::AI::BehaviorTree::DataTypes dataType, unsigned int index) {
    /* XP2 assembly
    0x26c43b0: push   rbp
    0x26c43b1: push   r15
    0x26c43b3: push   r14
    0x26c43b5: push   rbx
    0x26c43b6: push   rax
    0x26c43b7: mov    r14d,ecx
    0x26c43ba: mov    r15d,edx
    0x26c43bd: mov    rbp,rdi
    0x26c43c0: mov    DWORD PTR [rsp+0x4],esi
    0x26c43c4: call   1eca580 <Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26c43c9: mov    rbx,rax
    0x26c43cc: mov    rdi,rbp
    0x26c43cf: call   1f29920 <Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26c43d4: lea    rdx,[rsp+0x4]
    0x26c43d9: mov    rdi,rbx
    0x26c43dc: mov    rsi,rax
    0x26c43df: call   26c4410 <GameCore::AI::BehaviorTree::DataEntry* eastl::find_if<GameCore::AI::BehaviorTree::DataEntry*, GameCore::AI::BehaviorTree::StringTable::SetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int)::$_1>(GameCore::AI::BehaviorTree::DataEntry*, GameCore::AI::BehaviorTree::DataEntry*, GameCore::AI::BehaviorTree::StringTable::SetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int)::$_1)>
    0x26c43e4: mov    rbx,rax
    0x26c43e7: mov    rdi,rbp
    0x26c43ea: call   1f29920 <Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26c43ef: cmp    rbx,rax
    0x26c43f2: je     26c4403
    0x26c43f4: movsxd rax,r15d
    0x26c43f7: cmp    DWORD PTR [rbx+rax*4+0x4],0xffffffff
    0x26c43fc: jne    26c4403
    0x26c43fe: mov    DWORD PTR [rbx+rax*4+0x4],r14d
    0x26c4403: add    rsp,0x8
    0x26c4407: pop    rbx
    0x26c4408: pop    r14
    0x26c440a: pop    r15
    0x26c440c: pop    rbp
    0x26c440d: ret
    */
    throw "TODO: reconstruct 0x26c43b0";
}
// XP2 pending 0x26c43a0
void GameCore::AI::BehaviorTree::StringTable::Clear() {
    /* XP2 assembly
    0x26c43a0: jmp    1e2f180 <Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    */
    throw "TODO: reconstruct 0x26c43a0";
}
// XP2 pending 0x26c38a0
void GameCore::AI::BehaviorTree::StringTable::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26c38a0: push   r14
    0x26c38a2: push   rbx
    0x26c38a3: push   rax
    0x26c38a4: mov    rbx,rsi
    0x26c38a7: mov    r14,rdi
    0x26c38aa: lea    rsi,[rsp+0x4]
    0x26c38af: mov    rdi,rbx
    0x26c38b2: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x26c38b7: mov    rdi,rbx
    0x26c38ba: mov    rsi,r14
    0x26c38bd: call   1e0a060 <Serialization::IStream& Serialization::operator>><GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26c38c2: add    rsp,0x8
    0x26c38c6: pop    rbx
    0x26c38c7: pop    r14
    0x26c38c9: ret
    */
    throw "TODO: reconstruct 0x26c38a0";
}
// XP2 pending 0x26c3840
void GameCore::AI::BehaviorTree::StringTable::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26c3840: push   r14
    0x26c3842: push   rbx
    0x26c3843: push   rax
    0x26c3844: mov    rbx,rsi
    0x26c3847: mov    r14,rdi
    0x26c384a: mov    DWORD PTR [rsp+0x4],0x1
    0x26c3852: lea    rsi,[rsp+0x4]
    0x26c3857: mov    rdi,rbx
    0x26c385a: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26c385f: mov    rdi,rbx
    0x26c3862: mov    rsi,r14
    0x26c3865: call   1e65c80 <Serialization::OStream& Serialization::operator<< <GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26c386a: add    rsp,0x8
    0x26c386e: pop    rbx
    0x26c386f: pop    r14
    0x26c3871: ret
    */
    throw "TODO: reconstruct 0x26c3840";
}
#endif // XP2 scaffold
