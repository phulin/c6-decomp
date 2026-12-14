
#if 0 // XP2 scaffold
// GameCore::Definition::Building
// XP2 pending 0x2224640
GameCore::Definition::Building::Building() {
    /* XP2 assembly
    0x2224640: push   rbp
    0x2224641: push   r15
    0x2224643: push   r14
    0x2224645: push   r13
    0x2224647: push   r12
    0x2224649: push   rbx
    0x222464a: sub    rsp,0x68
    0x222464e: mov    rbx,rdi
    0x2224651: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2224656: mov    rax,QWORD PTR [rip+0x18f7403]        # 3b1ba60 <vtable for GameCore::Definition::Building+0xf7f38>
    0x222465d: add    rax,0x10
    0x2224661: mov    QWORD PTR [rbx],rax
    0x2224664: lea    rdi,[rbx+0x4c]
    0x2224668: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x222466d: lea    rdi,[rbx+0x54]
    0x2224671: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2224676: lea    r15,[rbx+0x60]
    0x222467a: mov    rdi,r15
    0x222467d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2224682: lea    rbp,[rbx+0x68]
    0x2224686: mov    rdi,rbp
    0x2224689: mov    QWORD PTR [rsp+0x60],r15
    0x222468e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2224693: lea    r12,[rbx+0x70]
    0x2224697: mov    rdi,r12
    0x222469a: mov    QWORD PTR [rsp+0x58],rbp
    0x222469f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22246a4: lea    r14,[rbx+0x78]
    0x22246a8: mov    rdi,r14
    0x22246ab: mov    QWORD PTR [rsp+0x50],r12
    0x22246b0: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22246b5: lea    r13,[rbx+0x88]
    0x22246bc: mov    rdi,r13
    0x22246bf: mov    QWORD PTR [rsp+0x48],r14
    0x22246c4: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22246c9: lea    rdi,[rbx+0x98]
    0x22246d0: mov    QWORD PTR [rsp+0x38],rdi
    0x22246d5: mov    QWORD PTR [rsp+0x40],r13
    0x22246da: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22246df: lea    rdi,[rbx+0xa8]
    0x22246e6: mov    QWORD PTR [rsp+0x30],rdi
    0x22246eb: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22246f0: lea    rdi,[rbx+0xb8]
    0x22246f7: mov    QWORD PTR [rsp+0x28],rdi
    0x22246fc: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224701: lea    rdi,[rbx+0xc8]
    0x2224708: mov    QWORD PTR [rsp+0x20],rdi
    0x222470d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224712: lea    rdi,[rbx+0xd8]
    0x2224719: mov    QWORD PTR [rsp+0x18],rdi
    0x222471e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224723: lea    rbp,[rbx+0xe8]
    0x222472a: mov    rdi,rbp
    0x222472d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224732: mov    QWORD PTR [rsp+0x10],rbp
    0x2224737: lea    rbp,[rbx+0xf8]
    0x222473e: mov    rdi,rbp
    0x2224741: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224746: lea    r12,[rbx+0x108]
    0x222474d: mov    rdi,r12
    0x2224750: mov    QWORD PTR [rsp+0x8],rbp
    0x2224755: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222475a: lea    r13,[rbx+0x118]
    0x2224761: mov    rdi,r13
    0x2224764: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224769: lea    rbp,[rbx+0x128]
    0x2224770: mov    rdi,rbp
    0x2224773: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224778: lea    r14,[rbx+0x138]
    0x222477f: mov    rdi,r14
    0x2224782: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224787: lea    rdi,[rbx+0x148]
    0x222478e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224793: lea    rdi,[rbx+0x15a]
    0x222479a: call   1ea2c90 <GameCore::Optional<bool>::Optional()@plt>
    0x222479f: lea    rdi,[rbx+0x15c]
    0x22247a6: call   1ea2c90 <GameCore::Optional<bool>::Optional()@plt>
    0x22247ab: lea    rdi,[rbx+0x178]
    0x22247b2: call   1fb72e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_CitizenYieldChange>::DefinitionReferenceCollection()@plt>
    0x22247b7: lea    rdi,[rbx+0x198]
    0x22247be: call   1ea83e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::DefinitionReferenceCollection()@plt>
    0x22247c3: lea    rdi,[rbx+0x1b0]
    0x22247ca: call   1f81330 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatPersonPoint>::DefinitionReferenceCollection()@plt>
    0x22247cf: lea    rdi,[rbx+0x1c8]
    0x22247d6: call   1e31610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork>::DefinitionReferenceCollection()@plt>
    0x22247db: lea    rdi,[rbx+0x1e0]
    0x22247e2: call   1f7c440 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding>::DefinitionReferenceCollection()@plt>
    0x22247e7: lea    rdi,[rbx+0x1f8]
    0x22247ee: call   1ea83e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::DefinitionReferenceCollection()@plt>
    0x22247f3: lea    rdi,[rbx+0x230]
    0x22247fa: call   1f03830 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>::DefinitionReferenceCollection()@plt>
    0x22247ff: lea    rdi,[rbx+0x248]
    0x2224806: call   1f03830 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>::DefinitionReferenceCollection()@plt>
    0x222480b: lea    rdi,[rbx+0x260]
    0x2224812: call   1ee2050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::DefinitionReferenceCollection()@plt>
    0x2224817: lea    rdi,[rbx+0x278]
    0x222481e: call   1f3dfd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::DefinitionReferenceCollection()@plt>
    0x2224823: lea    rdi,[rbx+0x298]
    0x222482a: call   1eff0a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::DefinitionReferenceCollection()@plt>
    0x222482f: lea    rdi,[rbx+0x2b0]
    0x2224836: call   1ee2050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::DefinitionReferenceCollection()@plt>
    0x222483b: lea    rdi,[rbx+0x2c8]
    0x2224842: call   1fa5ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::DefinitionReferenceCollection()@plt>
    0x2224847: lea    rdi,[rbx+0x2e0]
    0x222484e: call   1f8cec0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange>::DefinitionReferenceCollection()@plt>
    0x2224853: lea    rdi,[rbx+0x2f8]
    0x222485a: call   1ed7580 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldDistrictCopy>::DefinitionReferenceCollection()@plt>
    0x222485f: add    rbx,0x310
    0x2224866: mov    rdi,rbx
    0x2224869: add    rsp,0x68
    0x222486d: pop    rbx
    0x222486e: pop    r12
    0x2224870: pop    r13
    0x2224872: pop    r14
    0x2224874: pop    r15
    0x2224876: pop    rbp
    0x2224877: jmp    1e4b530 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldPerEra>::DefinitionReferenceCollection()@plt>
    0x222487c: mov    r15,rax
    0x222487f: mov    rdi,r14
    0x2224882: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2224887: jmp    222488c
    0x2224889: mov    r15,rax
    0x222488c: mov    rdi,rbp
    0x222488f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2224894: jmp    2224899
    0x2224896: mov    r15,rax
    0x2224899: mov    rdi,r13
    0x222489c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22248a1: jmp    22248a6
    0x22248a3: mov    r15,rax
    0x22248a6: mov    rdi,r12
    0x22248a9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22248ae: jmp    22248b3
    0x22248b0: mov    r15,rax
    0x22248b3: mov    rdi,QWORD PTR [rsp+0x8]
    0x22248b8: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22248bd: mov    rdi,QWORD PTR [rsp+0x10]
    0x22248c2: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22248c7: mov    rdi,QWORD PTR [rsp+0x18]
    0x22248cc: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22248d1: mov    rdi,QWORD PTR [rsp+0x20]
    0x22248d6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22248db: mov    rdi,QWORD PTR [rsp+0x28]
    0x22248e0: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22248e5: mov    rdi,QWORD PTR [rsp+0x30]
    0x22248ea: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22248ef: mov    rdi,QWORD PTR [rsp+0x38]
    0x22248f4: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22248f9: mov    rdi,QWORD PTR [rsp+0x40]
    0x22248fe: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2224903: mov    rdi,QWORD PTR [rsp+0x48]
    0x2224908: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222490d: mov    rdi,QWORD PTR [rsp+0x50]
    0x2224912: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2224917: mov    rdi,QWORD PTR [rsp+0x58]
    0x222491c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2224921: mov    rdi,QWORD PTR [rsp+0x60]
    0x2224926: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222492b: mov    rdi,rbx
    0x222492e: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2224933: mov    rdi,r15
    0x2224936: call   1f76d40 <_Unwind_Resume@plt>
    0x222493b: mov    r15,rax
    0x222493e: jmp    22248bd
    0x2224943: mov    r15,rax
    0x2224946: jmp    22248c7
    0x222494b: mov    r15,rax
    0x222494e: jmp    22248d1
    0x2224950: mov    r15,rax
    0x2224953: jmp    22248db
    0x2224955: mov    r15,rax
    0x2224958: jmp    22248e5
    0x222495a: mov    r15,rax
    0x222495d: jmp    22248ef
    0x222495f: mov    r15,rax
    0x2224962: jmp    22248f9
    0x2224964: mov    r15,rax
    0x2224967: jmp    2224903
    0x2224969: mov    r15,rax
    0x222496c: jmp    222490d
    0x222496e: mov    r15,rax
    0x2224971: jmp    2224917
    0x2224973: mov    r15,rax
    0x2224976: jmp    2224921
    0x2224978: mov    r15,rax
    0x222497b: jmp    222492b
    */
    throw "TODO: reconstruct 0x2224640";
}
// XP2 pending 0x2278f70
GameCore::Definition::Building::~Building() {
    /* XP2 assembly
    0x2278f70: push   rbx
    0x2278f71: mov    rbx,rdi
    0x2278f74: mov    rax,QWORD PTR [rip+0x18a2ae5]        # 3b1ba60 <vtable for GameCore::Definition::Building+0xf7f38>
    0x2278f7b: add    rax,0x10
    0x2278f7f: mov    QWORD PTR [rbx],rax
    0x2278f82: lea    rdi,[rbx+0x310]
    0x2278f89: call   1edcd30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldPerEra>::~DefinitionReferenceCollection()@plt>
    0x2278f8e: lea    rdi,[rbx+0x2f8]
    0x2278f95: call   1e405a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldDistrictCopy>::~DefinitionReferenceCollection()@plt>
    0x2278f9a: lea    rdi,[rbx+0x2e0]
    0x2278fa1: call   1ecfaf0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x2278fa6: lea    rdi,[rbx+0x2c8]
    0x2278fad: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x2278fb2: lea    rdi,[rbx+0x2b0]
    0x2278fb9: call   1eaf8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::~DefinitionReferenceCollection()@plt>
    0x2278fbe: lea    rdi,[rbx+0x298]
    0x2278fc5: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x2278fca: lea    rdi,[rbx+0x278]
    0x2278fd1: call   1eb9380 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::~DefinitionReferenceCollection()@plt>
    0x2278fd6: lea    rdi,[rbx+0x260]
    0x2278fdd: call   1eaf8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::~DefinitionReferenceCollection()@plt>
    0x2278fe2: lea    rdi,[rbx+0x248]
    0x2278fe9: call   1e3c2a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>::~DefinitionReferenceCollection()@plt>
    0x2278fee: lea    rdi,[rbx+0x230]
    0x2278ff5: call   1e3c2a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>::~DefinitionReferenceCollection()@plt>
    0x2278ffa: lea    rdi,[rbx+0x1f8]
    0x2279001: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x2279006: lea    rdi,[rbx+0x1e0]
    0x227900d: call   1e448c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding>::~DefinitionReferenceCollection()@plt>
    0x2279012: lea    rdi,[rbx+0x1c8]
    0x2279019: call   1e47240 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork>::~DefinitionReferenceCollection()@plt>
    0x227901e: lea    rdi,[rbx+0x1b0]
    0x2279025: call   1f5fca0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatPersonPoint>::~DefinitionReferenceCollection()@plt>
    0x227902a: lea    rdi,[rbx+0x198]
    0x2279031: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x2279036: lea    rdi,[rbx+0x178]
    0x227903d: call   1f00f30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_CitizenYieldChange>::~DefinitionReferenceCollection()@plt>
    0x2279042: lea    rdi,[rbx+0x148]
    0x2279049: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227904e: lea    rdi,[rbx+0x138]
    0x2279055: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227905a: lea    rdi,[rbx+0x128]
    0x2279061: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2279066: lea    rdi,[rbx+0x118]
    0x227906d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2279072: lea    rdi,[rbx+0x108]
    0x2279079: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227907e: lea    rdi,[rbx+0xf8]
    0x2279085: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227908a: lea    rdi,[rbx+0xe8]
    0x2279091: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2279096: lea    rdi,[rbx+0xd8]
    0x227909d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22790a2: lea    rdi,[rbx+0xc8]
    0x22790a9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22790ae: lea    rdi,[rbx+0xb8]
    0x22790b5: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22790ba: lea    rdi,[rbx+0xa8]
    0x22790c1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22790c6: lea    rdi,[rbx+0x98]
    0x22790cd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22790d2: lea    rdi,[rbx+0x88]
    0x22790d9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22790de: lea    rdi,[rbx+0x78]
    0x22790e2: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22790e7: lea    rdi,[rbx+0x70]
    0x22790eb: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22790f0: lea    rdi,[rbx+0x68]
    0x22790f4: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22790f9: lea    rdi,[rbx+0x60]
    0x22790fd: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279102: mov    rdi,rbx
    0x2279105: pop    rbx
    0x2279106: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2278f70";
}
// XP2 pending 0x2279110
GameCore::Definition::Building::~Building() {
    /* XP2 assembly
    0x2279110: push   rbx
    0x2279111: mov    rbx,rdi
    0x2279114: call   1f98610 <GameCore::Definition::Building::~Building()@plt>
    0x2279119: mov    rdi,rbx
    0x227911c: pop    rbx
    0x227911d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2279110";
}
// XP2 pending 0x2112770
int32 GameCore::Definition::Building::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2112770: mov    eax,DWORD PTR [rdi+0x10]
    0x2112773: ret
    */
    throw "TODO: reconstruct 0x2112770";
}
// XP2 pending 0x2224980
void GameCore::Definition::Building::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2224980: mov    DWORD PTR [rdi+0x10],esi
    0x2224983: ret
    */
    throw "TODO: reconstruct 0x2224980";
}
// XP2 pending 0x22b09e0
void GameCore::Definition::Building::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22b09e0: mov    DWORD PTR [rdi+0x14],esi
    0x22b09e3: ret
    */
    throw "TODO: reconstruct 0x22b09e0";
}
// XP2 pending 0x2224990
void GameCore::Definition::Building::SetIsAdjacentCapital(bool adjacentCapital) {
    /* XP2 assembly
    0x2224990: movzx  eax,WORD PTR [rdi+0x158]
    0x2224997: and    eax,0xfffe
    0x222499c: or     eax,esi
    0x222499e: mov    WORD PTR [rdi+0x158],ax
    0x22249a5: ret
    */
    throw "TODO: reconstruct 0x2224990";
}
// XP2 pending 0x21ec670
void GameCore::Definition::Building::SetAdjacentDistrict(const char * adjacentDistrict) {
    /* XP2 assembly
    0x21ec670: push   r15
    0x21ec672: push   r14
    0x21ec674: push   rbx
    0x21ec675: sub    rsp,0x10
    0x21ec679: mov    rbx,rsi
    0x21ec67c: mov    r14,rdi
    0x21ec67f: test   rbx,rbx
    0x21ec682: je     21ec6b4
    0x21ec684: lea    r15,[rsp+0x8]
    0x21ec689: mov    rdi,r15
    0x21ec68c: mov    rsi,rbx
    0x21ec68f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ec694: lea    rdi,[r14+0x78]
    0x21ec698: mov    rsi,r15
    0x21ec69b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ec6a0: lea    rdi,[rsp+0x8]
    0x21ec6a5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec6aa: mov    rdi,rbx
    0x21ec6ad: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ec6b2: jmp    21ec6bf
    0x21ec6b4: lea    rdi,[r14+0x78]
    0x21ec6b8: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ec6bd: xor    eax,eax
    0x21ec6bf: mov    DWORD PTR [r14+0x1c],eax
    0x21ec6c3: add    rsp,0x10
    0x21ec6c7: pop    rbx
    0x21ec6c8: pop    r14
    0x21ec6ca: pop    r15
    0x21ec6cc: ret
    0x21ec6cd: mov    rbx,rax
    0x21ec6d0: lea    rdi,[rsp+0x8]
    0x21ec6d5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec6da: mov    rdi,rbx
    0x21ec6dd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ec670";
}
// XP2 pending 0x21ec6f0
void GameCore::Definition::Building::SetAdjacentImprovement(const char * adjacentImprovement) {
    /* XP2 assembly
    0x21ec6f0: push   r14
    0x21ec6f2: push   rbx
    0x21ec6f3: push   rax
    0x21ec6f4: mov    rbx,rdi
    0x21ec6f7: test   rsi,rsi
    0x21ec6fa: je     21ec729
    0x21ec6fc: mov    r14,rsp
    0x21ec6ff: mov    rdi,r14
    0x21ec702: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ec707: add    rbx,0x88
    0x21ec70e: mov    rdi,rbx
    0x21ec711: mov    rsi,r14
    0x21ec714: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ec719: mov    rdi,rsp
    0x21ec71c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec721: add    rsp,0x8
    0x21ec725: pop    rbx
    0x21ec726: pop    r14
    0x21ec728: ret
    0x21ec729: add    rbx,0x88
    0x21ec730: mov    rdi,rbx
    0x21ec733: add    rsp,0x8
    0x21ec737: pop    rbx
    0x21ec738: pop    r14
    0x21ec73a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ec73f: mov    rbx,rax
    0x21ec742: mov    rdi,rsp
    0x21ec745: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec74a: mov    rdi,rbx
    0x21ec74d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ec6f0";
}
// XP2 pending 0x21ec760
void GameCore::Definition::Building::SetAdjacentResource(const char * adjacentResource) {
    /* XP2 assembly
    0x21ec760: push   r14
    0x21ec762: push   rbx
    0x21ec763: push   rax
    0x21ec764: mov    rbx,rdi
    0x21ec767: test   rsi,rsi
    0x21ec76a: je     21ec799
    0x21ec76c: mov    r14,rsp
    0x21ec76f: mov    rdi,r14
    0x21ec772: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ec777: add    rbx,0x98
    0x21ec77e: mov    rdi,rbx
    0x21ec781: mov    rsi,r14
    0x21ec784: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ec789: mov    rdi,rsp
    0x21ec78c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec791: add    rsp,0x8
    0x21ec795: pop    rbx
    0x21ec796: pop    r14
    0x21ec798: ret
    0x21ec799: add    rbx,0x98
    0x21ec7a0: mov    rdi,rbx
    0x21ec7a3: add    rsp,0x8
    0x21ec7a7: pop    rbx
    0x21ec7a8: pop    r14
    0x21ec7aa: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ec7af: mov    rbx,rax
    0x21ec7b2: mov    rdi,rsp
    0x21ec7b5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec7ba: mov    rdi,rbx
    0x21ec7bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ec760";
}
// XP2 pending 0x22249b0
void GameCore::Definition::Building::SetIsAdjacentToMountain(bool adjacentToMountain) {
    /* XP2 assembly
    0x22249b0: movzx  eax,WORD PTR [rdi+0x158]
    0x22249b7: and    eax,0xfffd
    0x22249bc: lea    eax,[rax+rsi*2]
    0x22249bf: mov    WORD PTR [rdi+0x158],ax
    0x22249c6: ret
    */
    throw "TODO: reconstruct 0x22249b0";
}
// XP2 pending 0x21ec7d0
void GameCore::Definition::Building::SetAdvisorType(const char * advisorType) {
    /* XP2 assembly
    0x21ec7d0: push   r14
    0x21ec7d2: push   rbx
    0x21ec7d3: push   rax
    0x21ec7d4: mov    rbx,rdi
    0x21ec7d7: test   rsi,rsi
    0x21ec7da: je     21ec809
    0x21ec7dc: mov    r14,rsp
    0x21ec7df: mov    rdi,r14
    0x21ec7e2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ec7e7: add    rbx,0xa8
    0x21ec7ee: mov    rdi,rbx
    0x21ec7f1: mov    rsi,r14
    0x21ec7f4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ec7f9: mov    rdi,rsp
    0x21ec7fc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec801: add    rsp,0x8
    0x21ec805: pop    rbx
    0x21ec806: pop    r14
    0x21ec808: ret
    0x21ec809: add    rbx,0xa8
    0x21ec810: mov    rdi,rbx
    0x21ec813: add    rsp,0x8
    0x21ec817: pop    rbx
    0x21ec818: pop    r14
    0x21ec81a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ec81f: mov    rbx,rax
    0x21ec822: mov    rdi,rsp
    0x21ec825: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec82a: mov    rdi,rbx
    0x21ec82d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ec7d0";
}
// XP2 pending 0x22249d0
void GameCore::Definition::Building::SetIsAllowsHolyCity(bool allowsHolyCity) {
    /* XP2 assembly
    0x22249d0: movzx  eax,WORD PTR [rdi+0x158]
    0x22249d7: and    eax,0xfffb
    0x22249dc: lea    eax,[rax+rsi*4]
    0x22249df: mov    WORD PTR [rdi+0x158],ax
    0x22249e6: ret
    */
    throw "TODO: reconstruct 0x22249d0";
}
// XP2 pending 0x21ec840
void GameCore::Definition::Building::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x21ec840: push   r14
    0x21ec842: push   rbx
    0x21ec843: push   rax
    0x21ec844: mov    rbx,rsi
    0x21ec847: mov    r14,rdi
    0x21ec84a: lea    rdi,[r14+0x60]
    0x21ec84e: test   rbx,rbx
    0x21ec851: je     21ec865
    0x21ec853: mov    rsi,rbx
    0x21ec856: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ec85b: mov    rdi,rbx
    0x21ec85e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ec863: jmp    21ec86c
    0x21ec865: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ec86a: xor    eax,eax
    0x21ec86c: mov    DWORD PTR [r14+0x18],eax
    0x21ec870: add    rsp,0x8
    0x21ec874: pop    rbx
    0x21ec875: pop    r14
    0x21ec877: ret
    */
    throw "TODO: reconstruct 0x21ec840";
}
// XP2 pending 0x22249f0
void GameCore::Definition::Building::SetIsCapital(bool capital) {
    /* XP2 assembly
    0x22249f0: movzx  eax,WORD PTR [rdi+0x158]
    0x22249f7: and    eax,0xfff7
    0x22249fc: lea    eax,[rax+rsi*8]
    0x22249ff: mov    WORD PTR [rdi+0x158],ax
    0x2224a06: ret
    */
    throw "TODO: reconstruct 0x22249f0";
}
// XP2 pending 0x2224a10
void GameCore::Definition::Building::SetCitizenSlots(const GameCore::Optional<int> & citizenSlots) {
    /* XP2 assembly
    0x2224a10: add    rdi,0x4c
    0x2224a14: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x2224a10";
}
// XP2 pending 0x21ec880
void GameCore::Definition::Building::SetCityAdjacentTerrain(const char * cityAdjacentTerrain) {
    /* XP2 assembly
    0x21ec880: push   r14
    0x21ec882: push   rbx
    0x21ec883: push   rax
    0x21ec884: mov    rbx,rdi
    0x21ec887: test   rsi,rsi
    0x21ec88a: je     21ec8b9
    0x21ec88c: mov    r14,rsp
    0x21ec88f: mov    rdi,r14
    0x21ec892: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ec897: add    rbx,0xb8
    0x21ec89e: mov    rdi,rbx
    0x21ec8a1: mov    rsi,r14
    0x21ec8a4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ec8a9: mov    rdi,rsp
    0x21ec8ac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec8b1: add    rsp,0x8
    0x21ec8b5: pop    rbx
    0x21ec8b6: pop    r14
    0x21ec8b8: ret
    0x21ec8b9: add    rbx,0xb8
    0x21ec8c0: mov    rdi,rbx
    0x21ec8c3: add    rsp,0x8
    0x21ec8c7: pop    rbx
    0x21ec8c8: pop    r14
    0x21ec8ca: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ec8cf: mov    rbx,rax
    0x21ec8d2: mov    rdi,rsp
    0x21ec8d5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec8da: mov    rdi,rbx
    0x21ec8dd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ec880";
}
// XP2 pending 0x2224a20
void GameCore::Definition::Building::SetIsCoast(const GameCore::Optional<bool> & coast) {
    /* XP2 assembly
    0x2224a20: add    rdi,0x15a
    0x2224a27: jmp    1eedc50 <GameCore::Optional<bool>::operator=(GameCore::Optional<bool> const&)@plt>
    */
    throw "TODO: reconstruct 0x2224a20";
}
// XP2 pending 0x2224a50
void GameCore::Definition::Building::SetCost(int32 cost) {
    /* XP2 assembly
    0x2224a50: mov    DWORD PTR [rdi+0x24],esi
    0x2224a53: ret
    */
    throw "TODO: reconstruct 0x2224a50";
}
// XP2 pending 0x2224a60
void GameCore::Definition::Building::SetDefenseModifier(int32 defenseModifier) {
    /* XP2 assembly
    0x2224a60: mov    DWORD PTR [rdi+0x28],esi
    0x2224a63: ret
    */
    throw "TODO: reconstruct 0x2224a60";
}
// XP2 pending 0x21ec8f0
void GameCore::Definition::Building::SetDescription(const char * description) {
    /* XP2 assembly
    0x21ec8f0: push   r14
    0x21ec8f2: push   rbx
    0x21ec8f3: push   rax
    0x21ec8f4: mov    rbx,rdi
    0x21ec8f7: test   rsi,rsi
    0x21ec8fa: je     21ec929
    0x21ec8fc: mov    r14,rsp
    0x21ec8ff: mov    rdi,r14
    0x21ec902: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ec907: add    rbx,0xc8
    0x21ec90e: mov    rdi,rbx
    0x21ec911: mov    rsi,r14
    0x21ec914: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ec919: mov    rdi,rsp
    0x21ec91c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec921: add    rsp,0x8
    0x21ec925: pop    rbx
    0x21ec926: pop    r14
    0x21ec928: ret
    0x21ec929: add    rbx,0xc8
    0x21ec930: mov    rdi,rbx
    0x21ec933: add    rsp,0x8
    0x21ec937: pop    rbx
    0x21ec938: pop    r14
    0x21ec93a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ec93f: mov    rbx,rax
    0x21ec942: mov    rdi,rsp
    0x21ec945: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec94a: mov    rdi,rbx
    0x21ec94d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ec8f0";
}
// XP2 pending 0x2224a70
void GameCore::Definition::Building::SetIsEnabledByReligion(bool enabledByReligion) {
    /* XP2 assembly
    0x2224a70: movzx  eax,WORD PTR [rdi+0x158]
    0x2224a77: shl    esi,0x4
    0x2224a7a: and    eax,0xffef
    0x2224a7f: or     eax,esi
    0x2224a81: mov    WORD PTR [rdi+0x158],ax
    0x2224a88: ret
    */
    throw "TODO: reconstruct 0x2224a70";
}
// XP2 pending 0x2224a90
void GameCore::Definition::Building::SetEntertainment(int32 entertainment) {
    /* XP2 assembly
    0x2224a90: mov    DWORD PTR [rdi+0x2c],esi
    0x2224a93: ret
    */
    throw "TODO: reconstruct 0x2224a90";
}
// XP2 pending 0x21ec960
void GameCore::Definition::Building::SetGovernmentTierRequirement(const char * governmentTierRequirement) {
    /* XP2 assembly
    0x21ec960: push   r14
    0x21ec962: push   rbx
    0x21ec963: push   rax
    0x21ec964: mov    rbx,rdi
    0x21ec967: test   rsi,rsi
    0x21ec96a: je     21ec999
    0x21ec96c: mov    r14,rsp
    0x21ec96f: mov    rdi,r14
    0x21ec972: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ec977: add    rbx,0xd8
    0x21ec97e: mov    rdi,rbx
    0x21ec981: mov    rsi,r14
    0x21ec984: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ec989: mov    rdi,rsp
    0x21ec98c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec991: add    rsp,0x8
    0x21ec995: pop    rbx
    0x21ec996: pop    r14
    0x21ec998: ret
    0x21ec999: add    rbx,0xd8
    0x21ec9a0: mov    rdi,rbx
    0x21ec9a3: add    rsp,0x8
    0x21ec9a7: pop    rbx
    0x21ec9a8: pop    r14
    0x21ec9aa: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ec9af: mov    rbx,rax
    0x21ec9b2: mov    rdi,rsp
    0x21ec9b5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec9ba: mov    rdi,rbx
    0x21ec9bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ec960";
}
// XP2 pending 0x2224aa0
void GameCore::Definition::Building::SetGrantFortification(int32 grantFortification) {
    /* XP2 assembly
    0x2224aa0: mov    DWORD PTR [rdi+0x30],esi
    0x2224aa3: ret
    */
    throw "TODO: reconstruct 0x2224aa0";
}
// XP2 pending 0x2224ab0
void GameCore::Definition::Building::SetHousing(int32 housing) {
    /* XP2 assembly
    0x2224ab0: mov    DWORD PTR [rdi+0x34],esi
    0x2224ab3: ret
    */
    throw "TODO: reconstruct 0x2224ab0";
}
// XP2 pending 0x2224ac0
void GameCore::Definition::Building::SetIsInternalOnly(bool internalOnly) {
    /* XP2 assembly
    0x2224ac0: movzx  eax,WORD PTR [rdi+0x158]
    0x2224ac7: shl    esi,0x5
    0x2224aca: and    eax,0xffdf
    0x2224acf: or     eax,esi
    0x2224ad1: mov    WORD PTR [rdi+0x158],ax
    0x2224ad8: ret
    */
    throw "TODO: reconstruct 0x2224ac0";
}
// XP2 pending 0x2224ae0
void GameCore::Definition::Building::SetIsIsWonder(bool isWonder) {
    /* XP2 assembly
    0x2224ae0: movzx  eax,WORD PTR [rdi+0x158]
    0x2224ae7: shl    esi,0x6
    0x2224aea: and    eax,0xffbf
    0x2224aef: or     eax,esi
    0x2224af1: mov    WORD PTR [rdi+0x158],ax
    0x2224af8: ret
    */
    throw "TODO: reconstruct 0x2224ae0";
}
// XP2 pending 0x2224b00
void GameCore::Definition::Building::SetMaintenance(int32 maintenance) {
    /* XP2 assembly
    0x2224b00: mov    DWORD PTR [rdi+0x38],esi
    0x2224b03: ret
    */
    throw "TODO: reconstruct 0x2224b00";
}
// XP2 pending 0x2224b10
void GameCore::Definition::Building::SetMaxPlayerInstances(int32 maxPlayerInstances) {
    /* XP2 assembly
    0x2224b10: mov    DWORD PTR [rdi+0x3c],esi
    0x2224b13: ret
    */
    throw "TODO: reconstruct 0x2224b10";
}
// XP2 pending 0x2224b20
void GameCore::Definition::Building::SetMaxWorldInstances(int32 maxWorldInstances) {
    /* XP2 assembly
    0x2224b20: mov    DWORD PTR [rdi+0x40],esi
    0x2224b23: ret
    */
    throw "TODO: reconstruct 0x2224b20";
}
// XP2 pending 0x2224b30
void GameCore::Definition::Building::SetIsMustBeAdjacentLand(bool mustBeAdjacentLand) {
    /* XP2 assembly
    0x2224b30: movzx  eax,WORD PTR [rdi+0x158]
    0x2224b37: shl    esi,0x7
    0x2224b3a: and    eax,0xff7f
    0x2224b3f: or     eax,esi
    0x2224b41: mov    WORD PTR [rdi+0x158],ax
    0x2224b48: ret
    */
    throw "TODO: reconstruct 0x2224b30";
}
// XP2 pending 0x2224b50
void GameCore::Definition::Building::SetIsMustBeLake(bool mustBeLake) {
    /* XP2 assembly
    0x2224b50: movzx  eax,WORD PTR [rdi+0x158]
    0x2224b57: shl    esi,0x8
    0x2224b5a: and    eax,0xfeff
    0x2224b5f: or     eax,esi
    0x2224b61: mov    WORD PTR [rdi+0x158],ax
    0x2224b68: ret
    */
    throw "TODO: reconstruct 0x2224b50";
}
// XP2 pending 0x2224b70
void GameCore::Definition::Building::SetIsMustNotBeLake(bool mustNotBeLake) {
    /* XP2 assembly
    0x2224b70: movzx  eax,WORD PTR [rdi+0x158]
    0x2224b77: shl    esi,0x9
    0x2224b7a: and    eax,0xfdff
    0x2224b7f: or     eax,esi
    0x2224b81: mov    WORD PTR [rdi+0x158],ax
    0x2224b88: ret
    */
    throw "TODO: reconstruct 0x2224b70";
}
// XP2 pending 0x1fe51c0
bool GameCore::Definition::Building::IsMustPurchase() const {
    /* XP2 assembly
    0x1fe51c0: mov    al,BYTE PTR [rdi+0x159]
    0x1fe51c6: and    al,0x4
    0x1fe51c8: shr    al,0x2
    0x1fe51cb: ret
    */
    throw "TODO: reconstruct 0x1fe51c0";
}
// XP2 pending 0x2224b90
void GameCore::Definition::Building::SetIsMustPurchase(bool mustPurchase) {
    /* XP2 assembly
    0x2224b90: movzx  eax,WORD PTR [rdi+0x158]
    0x2224b97: shl    esi,0xa
    0x2224b9a: and    eax,0xfbff
    0x2224b9f: or     eax,esi
    0x2224ba1: mov    WORD PTR [rdi+0x158],ax
    0x2224ba8: ret
    */
    throw "TODO: reconstruct 0x2224b90";
}
// XP2 pending 0x21ec9d0
void GameCore::Definition::Building::SetName(const char * name) {
    /* XP2 assembly
    0x21ec9d0: add    rdi,0x68
    0x21ec9d4: test   rsi,rsi
    0x21ec9d7: je     21ec9de
    0x21ec9d9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ec9de: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21ec9d0";
}
// XP2 pending 0x21ec9f0
void GameCore::Definition::Building::SetObsoleteEra(const char * obsoleteEra) {
    /* XP2 assembly
    0x21ec9f0: add    rdi,0x70
    0x21ec9f4: test   rsi,rsi
    0x21ec9f7: je     21ec9fe
    0x21ec9f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ec9fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21ec9f0";
}
// XP2 pending 0x2224bb0
void GameCore::Definition::Building::SetOuterDefenseHitPoints(const GameCore::Optional<int> & outerDefenseHitPoints) {
    /* XP2 assembly
    0x2224bb0: add    rdi,0x54
    0x2224bb4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x2224bb0";
}
// XP2 pending 0x2224bc0
void GameCore::Definition::Building::SetOuterDefenseStrength(int32 outerDefenseStrength) {
    /* XP2 assembly
    0x2224bc0: mov    DWORD PTR [rdi+0x44],esi
    0x2224bc3: ret
    */
    throw "TODO: reconstruct 0x2224bc0";
}
// XP2 pending 0x21eca10
void GameCore::Definition::Building::SetPrereqCivic(const char * prereqCivic) {
    /* XP2 assembly
    0x21eca10: push   r14
    0x21eca12: push   rbx
    0x21eca13: push   rax
    0x21eca14: mov    rbx,rdi
    0x21eca17: test   rsi,rsi
    0x21eca1a: je     21eca49
    0x21eca1c: mov    r14,rsp
    0x21eca1f: mov    rdi,r14
    0x21eca22: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eca27: add    rbx,0xe8
    0x21eca2e: mov    rdi,rbx
    0x21eca31: mov    rsi,r14
    0x21eca34: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eca39: mov    rdi,rsp
    0x21eca3c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eca41: add    rsp,0x8
    0x21eca45: pop    rbx
    0x21eca46: pop    r14
    0x21eca48: ret
    0x21eca49: add    rbx,0xe8
    0x21eca50: mov    rdi,rbx
    0x21eca53: add    rsp,0x8
    0x21eca57: pop    rbx
    0x21eca58: pop    r14
    0x21eca5a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eca5f: mov    rbx,rax
    0x21eca62: mov    rdi,rsp
    0x21eca65: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eca6a: mov    rdi,rbx
    0x21eca6d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21eca10";
}
// XP2 pending 0x21eca80
void GameCore::Definition::Building::SetPrereqDistrict(const char * prereqDistrict) {
    /* XP2 assembly
    0x21eca80: push   r14
    0x21eca82: push   rbx
    0x21eca83: push   rax
    0x21eca84: mov    rbx,rdi
    0x21eca87: test   rsi,rsi
    0x21eca8a: je     21ecab9
    0x21eca8c: mov    r14,rsp
    0x21eca8f: mov    rdi,r14
    0x21eca92: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eca97: add    rbx,0xf8
    0x21eca9e: mov    rdi,rbx
    0x21ecaa1: mov    rsi,r14
    0x21ecaa4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ecaa9: mov    rdi,rsp
    0x21ecaac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ecab1: add    rsp,0x8
    0x21ecab5: pop    rbx
    0x21ecab6: pop    r14
    0x21ecab8: ret
    0x21ecab9: add    rbx,0xf8
    0x21ecac0: mov    rdi,rbx
    0x21ecac3: add    rsp,0x8
    0x21ecac7: pop    rbx
    0x21ecac8: pop    r14
    0x21ecaca: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ecacf: mov    rbx,rax
    0x21ecad2: mov    rdi,rsp
    0x21ecad5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ecada: mov    rdi,rbx
    0x21ecadd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21eca80";
}
// XP2 pending 0x21ecaf0
void GameCore::Definition::Building::SetPrereqTech(const char * prereqTech) {
    /* XP2 assembly
    0x21ecaf0: push   r14
    0x21ecaf2: push   rbx
    0x21ecaf3: push   rax
    0x21ecaf4: mov    rbx,rdi
    0x21ecaf7: test   rsi,rsi
    0x21ecafa: je     21ecb29
    0x21ecafc: mov    r14,rsp
    0x21ecaff: mov    rdi,r14
    0x21ecb02: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ecb07: add    rbx,0x108
    0x21ecb0e: mov    rdi,rbx
    0x21ecb11: mov    rsi,r14
    0x21ecb14: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ecb19: mov    rdi,rsp
    0x21ecb1c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ecb21: add    rsp,0x8
    0x21ecb25: pop    rbx
    0x21ecb26: pop    r14
    0x21ecb28: ret
    0x21ecb29: add    rbx,0x108
    0x21ecb30: mov    rdi,rbx
    0x21ecb33: add    rsp,0x8
    0x21ecb37: pop    rbx
    0x21ecb38: pop    r14
    0x21ecb3a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ecb3f: mov    rbx,rax
    0x21ecb42: mov    rdi,rsp
    0x21ecb45: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ecb4a: mov    rdi,rbx
    0x21ecb4d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ecaf0";
}
// XP2 pending 0x200dd40
uint32 GameCore::Definition::Building::GetPurchaseYieldHash() const {
    /* XP2 assembly
    0x200dd40: mov    eax,DWORD PTR [rdi+0x20]
    0x200dd43: ret
    */
    throw "TODO: reconstruct 0x200dd40";
}
// XP2 pending 0x21ecb60
void GameCore::Definition::Building::SetPurchaseYield(const char * purchaseYield) {
    /* XP2 assembly
    0x21ecb60: push   r15
    0x21ecb62: push   r14
    0x21ecb64: push   rbx
    0x21ecb65: sub    rsp,0x10
    0x21ecb69: mov    rbx,rsi
    0x21ecb6c: mov    r14,rdi
    0x21ecb6f: test   rbx,rbx
    0x21ecb72: je     21ecba7
    0x21ecb74: lea    r15,[rsp+0x8]
    0x21ecb79: mov    rdi,r15
    0x21ecb7c: mov    rsi,rbx
    0x21ecb7f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ecb84: lea    rdi,[r14+0x118]
    0x21ecb8b: mov    rsi,r15
    0x21ecb8e: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ecb93: lea    rdi,[rsp+0x8]
    0x21ecb98: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ecb9d: mov    rdi,rbx
    0x21ecba0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ecba5: jmp    21ecbb5
    0x21ecba7: lea    rdi,[r14+0x118]
    0x21ecbae: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ecbb3: xor    eax,eax
    0x21ecbb5: mov    DWORD PTR [r14+0x20],eax
    0x21ecbb9: add    rsp,0x10
    0x21ecbbd: pop    rbx
    0x21ecbbe: pop    r14
    0x21ecbc0: pop    r15
    0x21ecbc2: ret
    0x21ecbc3: mov    rbx,rax
    0x21ecbc6: lea    rdi,[rsp+0x8]
    0x21ecbcb: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ecbd0: mov    rdi,rbx
    0x21ecbd3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ecb60";
}
// XP2 pending 0x21ecbe0
void GameCore::Definition::Building::SetQuote(const char * quote) {
    /* XP2 assembly
    0x21ecbe0: push   r14
    0x21ecbe2: push   rbx
    0x21ecbe3: push   rax
    0x21ecbe4: mov    rbx,rdi
    0x21ecbe7: test   rsi,rsi
    0x21ecbea: je     21ecc19
    0x21ecbec: mov    r14,rsp
    0x21ecbef: mov    rdi,r14
    0x21ecbf2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ecbf7: add    rbx,0x128
    0x21ecbfe: mov    rdi,rbx
    0x21ecc01: mov    rsi,r14
    0x21ecc04: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ecc09: mov    rdi,rsp
    0x21ecc0c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ecc11: add    rsp,0x8
    0x21ecc15: pop    rbx
    0x21ecc16: pop    r14
    0x21ecc18: ret
    0x21ecc19: add    rbx,0x128
    0x21ecc20: mov    rdi,rbx
    0x21ecc23: add    rsp,0x8
    0x21ecc27: pop    rbx
    0x21ecc28: pop    r14
    0x21ecc2a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ecc2f: mov    rbx,rax
    0x21ecc32: mov    rdi,rsp
    0x21ecc35: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ecc3a: mov    rdi,rbx
    0x21ecc3d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ecbe0";
}
// XP2 pending 0x21ecc50
void GameCore::Definition::Building::SetQuoteAudio(const char * quoteAudio) {
    /* XP2 assembly
    0x21ecc50: push   r14
    0x21ecc52: push   rbx
    0x21ecc53: push   rax
    0x21ecc54: mov    rbx,rdi
    0x21ecc57: test   rsi,rsi
    0x21ecc5a: je     21ecc89
    0x21ecc5c: mov    r14,rsp
    0x21ecc5f: mov    rdi,r14
    0x21ecc62: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ecc67: add    rbx,0x138
    0x21ecc6e: mov    rdi,rbx
    0x21ecc71: mov    rsi,r14
    0x21ecc74: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ecc79: mov    rdi,rsp
    0x21ecc7c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ecc81: add    rsp,0x8
    0x21ecc85: pop    rbx
    0x21ecc86: pop    r14
    0x21ecc88: ret
    0x21ecc89: add    rbx,0x138
    0x21ecc90: mov    rdi,rbx
    0x21ecc93: add    rsp,0x8
    0x21ecc97: pop    rbx
    0x21ecc98: pop    r14
    0x21ecc9a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ecc9f: mov    rbx,rax
    0x21ecca2: mov    rdi,rsp
    0x21ecca5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eccaa: mov    rdi,rbx
    0x21eccad: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ecc50";
}
// XP2 pending 0x2224bd0
void GameCore::Definition::Building::SetRegionalRange(int32 regionalRange) {
    /* XP2 assembly
    0x2224bd0: mov    DWORD PTR [rdi+0x48],esi
    0x2224bd3: ret
    */
    throw "TODO: reconstruct 0x2224bd0";
}
// XP2 pending 0x2224be0
void GameCore::Definition::Building::SetIsRequiresAdjacentRiver(bool requiresAdjacentRiver) {
    /* XP2 assembly
    0x2224be0: movzx  eax,WORD PTR [rdi+0x158]
    0x2224be7: shl    esi,0xb
    0x2224bea: and    eax,0xf7ff
    0x2224bef: or     eax,esi
    0x2224bf1: mov    WORD PTR [rdi+0x158],ax
    0x2224bf8: ret
    */
    throw "TODO: reconstruct 0x2224be0";
}
// XP2 pending 0x2224c00
void GameCore::Definition::Building::SetIsRequiresPlacement(bool requiresPlacement) {
    /* XP2 assembly
    0x2224c00: movzx  eax,WORD PTR [rdi+0x158]
    0x2224c07: shl    esi,0xc
    0x2224c0a: and    eax,0xefff
    0x2224c0f: or     eax,esi
    0x2224c11: mov    WORD PTR [rdi+0x158],ax
    0x2224c18: ret
    */
    throw "TODO: reconstruct 0x2224c00";
}
// XP2 pending 0x2224c20
void GameCore::Definition::Building::SetIsRequiresReligion(bool requiresReligion) {
    /* XP2 assembly
    0x2224c20: movzx  eax,WORD PTR [rdi+0x158]
    0x2224c27: shl    esi,0xd
    0x2224c2a: and    eax,0xdfff
    0x2224c2f: or     eax,esi
    0x2224c31: mov    WORD PTR [rdi+0x158],ax
    0x2224c38: ret
    */
    throw "TODO: reconstruct 0x2224c20";
}
// XP2 pending 0x2224c40
void GameCore::Definition::Building::SetIsRequiresRiver(bool requiresRiver) {
    /* XP2 assembly
    0x2224c40: movzx  eax,WORD PTR [rdi+0x158]
    0x2224c47: shl    esi,0xe
    0x2224c4a: and    eax,0xbfff
    0x2224c4f: or     eax,esi
    0x2224c51: mov    WORD PTR [rdi+0x158],ax
    0x2224c58: ret
    */
    throw "TODO: reconstruct 0x2224c40";
}
// XP2 pending 0x21eccc0
void GameCore::Definition::Building::SetTraitType(const char * traitType) {
    /* XP2 assembly
    0x21eccc0: push   r14
    0x21eccc2: push   rbx
    0x21eccc3: push   rax
    0x21eccc4: mov    rbx,rdi
    0x21eccc7: test   rsi,rsi
    0x21eccca: je     21eccf9
    0x21ecccc: mov    r14,rsp
    0x21ecccf: mov    rdi,r14
    0x21eccd2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eccd7: add    rbx,0x148
    0x21eccde: mov    rdi,rbx
    0x21ecce1: mov    rsi,r14
    0x21ecce4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ecce9: mov    rdi,rsp
    0x21eccec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eccf1: add    rsp,0x8
    0x21eccf5: pop    rbx
    0x21eccf6: pop    r14
    0x21eccf8: ret
    0x21eccf9: add    rbx,0x148
    0x21ecd00: mov    rdi,rbx
    0x21ecd03: add    rsp,0x8
    0x21ecd07: pop    rbx
    0x21ecd08: pop    r14
    0x21ecd0a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ecd0f: mov    rbx,rax
    0x21ecd12: mov    rdi,rsp
    0x21ecd15: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ecd1a: mov    rdi,rbx
    0x21ecd1d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21eccc0";
}
// XP2 pending 0x2224c60
void GameCore::Definition::Building::SetIsUnlocksGovernmentPolicy(const GameCore::Optional<bool> & unlocksGovernmentPolicy) {
    /* XP2 assembly
    0x2224c60: add    rdi,0x15c
    0x2224c67: jmp    1eedc50 <GameCore::Optional<bool>::operator=(GameCore::Optional<bool> const&)@plt>
    */
    throw "TODO: reconstruct 0x2224c60";
}
// XP2 pending 0x22845f0
void GameCore::Definition::Building::SetAdjacentDistrictReference(const GameCore::Definition::District * adjacentDistrictReference) {
    /* XP2 assembly
    0x22845f0: mov    QWORD PTR [rdi+0x160],rsi
    0x22845f7: ret
    */
    throw "TODO: reconstruct 0x22845f0";
}
// XP2 pending 0x2284620
void GameCore::Definition::Building::SetAdjacentImprovementReference(const GameCore::Definition::Improvement * adjacentImprovementReference) {
    /* XP2 assembly
    0x2284620: mov    QWORD PTR [rdi+0x168],rsi
    0x2284627: ret
    */
    throw "TODO: reconstruct 0x2284620";
}
// XP2 pending 0x2284650
void GameCore::Definition::Building::SetAdjacentResourceReference(const GameCore::Definition::Resource * adjacentResourceReference) {
    /* XP2 assembly
    0x2284650: mov    QWORD PTR [rdi+0x170],rsi
    0x2284657: ret
    */
    throw "TODO: reconstruct 0x2284650";
}
// XP2 pending 0x2284940
void GameCore::Definition::Building::SetCitizenYieldChangesReference(GameCore::Definition::Building_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference) {
    /* XP2 assembly
    0x2284940: add    rdi,0x178
    0x2284947: jmp    1f1e180 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_CitizenYieldChange>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_CitizenYieldChange>&&)@plt>
    */
    throw "TODO: reconstruct 0x2284940";
}
// XP2 pending 0x2284a00
void GameCore::Definition::Building::SetCityAdjacentTerrainReference(const GameCore::Definition::Terrain * cityAdjacentTerrainReference) {
    /* XP2 assembly
    0x2284a00: mov    QWORD PTR [rdi+0x190],rsi
    0x2284a07: ret
    */
    throw "TODO: reconstruct 0x2284a00";
}
// XP2 pending 0x1fe5340
const GameCore::Definition::BuildingReferenceCollection & GameCore::Definition::Building::GetDependentBuildingCollection() const {
    /* XP2 assembly
    0x1fe5340: lea    rax,[rdi+0x198]
    0x1fe5347: ret
    */
    throw "TODO: reconstruct 0x1fe5340";
}
// XP2 pending 0x2284c90
void GameCore::Definition::Building::SetDependentBuildingCollection(GameCore::Definition::BuildingReferenceCollection && dependentBuildingCollection) {
    /* XP2 assembly
    0x2284c90: add    rdi,0x198
    0x2284c97: jmp    1e12350 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    */
    throw "TODO: reconstruct 0x2284c90";
}
// XP2 pending 0x21d5270
const GameCore::Definition::Building_GreatPersonPointReferenceCollection & GameCore::Definition::Building::GetGreatPersonPointsReference() const {
    /* XP2 assembly
    0x21d5270: lea    rax,[rdi+0x1b0]
    0x21d5277: ret
    */
    throw "TODO: reconstruct 0x21d5270";
}
// XP2 pending 0x2285010
void GameCore::Definition::Building::SetGreatPersonPointsReference(GameCore::Definition::Building_GreatPersonPointReferenceCollection && greatPersonPointsReference) {
    /* XP2 assembly
    0x2285010: add    rdi,0x1b0
    0x2285017: jmp    1eca290 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatPersonPoint>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatPersonPoint>&&)@plt>
    */
    throw "TODO: reconstruct 0x2285010";
}
// XP2 pending 0x2285390
void GameCore::Definition::Building::SetGreatWorkCollection(GameCore::Definition::Building_GreatWorkReferenceCollection && greatWorkCollection) {
    /* XP2 assembly
    0x2285390: add    rdi,0x1c8
    0x2285397: jmp    1f010c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork>&&)@plt>
    */
    throw "TODO: reconstruct 0x2285390";
}
// XP2 pending 0x2285710
void GameCore::Definition::Building::SetMutuallyExclusiveBuildingReference(GameCore::Definition::MutuallyExclusiveBuildingReferenceCollection && mutuallyExclusiveBuildingReference) {
    /* XP2 assembly
    0x2285710: add    rdi,0x1e0
    0x2285717: jmp    1eeafa0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding>&&)@plt>
    */
    throw "TODO: reconstruct 0x2285710";
}
// XP2 pending 0x22857d0
void GameCore::Definition::Building::SetPrereqBuildingCollection(GameCore::Definition::BuildingReferenceCollection && prereqBuildingCollection) {
    /* XP2 assembly
    0x22857d0: add    rdi,0x1f8
    0x22857d7: jmp    1e12350 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    */
    throw "TODO: reconstruct 0x22857d0";
}
// XP2 pending 0x2285800
void GameCore::Definition::Building::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2285800: mov    QWORD PTR [rdi+0x210],rsi
    0x2285807: ret
    */
    throw "TODO: reconstruct 0x2285800";
}
// XP2 pending 0x2285830
void GameCore::Definition::Building::SetPrereqDistrictReference(const GameCore::Definition::District * prereqDistrictReference) {
    /* XP2 assembly
    0x2285830: mov    QWORD PTR [rdi+0x218],rsi
    0x2285837: ret
    */
    throw "TODO: reconstruct 0x2285830";
}
// XP2 pending 0x2285860
void GameCore::Definition::Building::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2285860: mov    QWORD PTR [rdi+0x220],rsi
    0x2285867: ret
    */
    throw "TODO: reconstruct 0x2285860";
}
// XP2 pending 0x1fe51d0
const GameCore::Definition::Yield * GameCore::Definition::Building::GetPurchaseYieldReference() const {
    /* XP2 assembly
    0x1fe51d0: mov    rax,QWORD PTR [rdi+0x228]
    0x1fe51d7: ret
    */
    throw "TODO: reconstruct 0x1fe51d0";
}
// XP2 pending 0x2285890
void GameCore::Definition::Building::SetPurchaseYieldReference(const GameCore::Definition::Yield * purchaseYieldReference) {
    /* XP2 assembly
    0x2285890: mov    QWORD PTR [rdi+0x228],rsi
    0x2285897: ret
    */
    throw "TODO: reconstruct 0x2285890";
}
// XP2 pending 0x2285b80
void GameCore::Definition::Building::SetReplacedByCollection(GameCore::Definition::BuildingReplaceReferenceCollection && replacedByCollection) {
    /* XP2 assembly
    0x2285b80: add    rdi,0x230
    0x2285b87: jmp    1ec6730 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>&&)@plt>
    */
    throw "TODO: reconstruct 0x2285b80";
}
// XP2 pending 0x2285c40
void GameCore::Definition::Building::SetReplacesCollection(GameCore::Definition::BuildingReplaceReferenceCollection && replacesCollection) {
    /* XP2 assembly
    0x2285c40: add    rdi,0x248
    0x2285c47: jmp    1ec6730 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>&&)@plt>
    */
    throw "TODO: reconstruct 0x2285c40";
}
// XP2 pending 0x2285ed0
void GameCore::Definition::Building::SetRequiredFeatures(GameCore::Definition::FeatureReferenceCollection && requiredFeatures) {
    /* XP2 assembly
    0x2285ed0: add    rdi,0x260
    0x2285ed7: jmp    1ef0860 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>&&)@plt>
    */
    throw "TODO: reconstruct 0x2285ed0";
}
// XP2 pending 0x2286250
void GameCore::Definition::Building::SetStartingBuildingCollection(GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection) {
    /* XP2 assembly
    0x2286250: add    rdi,0x278
    0x2286257: jmp    1e3d260 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>&&)@plt>
    */
    throw "TODO: reconstruct 0x2286250";
}
// XP2 pending 0x2286310
void GameCore::Definition::Building::SetTraitReference(const GameCore::Definition::Trait * traitReference) {
    /* XP2 assembly
    0x2286310: mov    QWORD PTR [rdi+0x290],rsi
    0x2286317: ret
    */
    throw "TODO: reconstruct 0x2286310";
}
// XP2 pending 0x21d5450
const GameCore::Definition::UnitReferenceCollection & GameCore::Definition::Building::GetUnitsPermittedCollection() const {
    /* XP2 assembly
    0x21d5450: lea    rax,[rdi+0x298]
    0x21d5457: ret
    */
    throw "TODO: reconstruct 0x21d5450";
}
// XP2 pending 0x22865a0
void GameCore::Definition::Building::SetUnitsPermittedCollection(GameCore::Definition::UnitReferenceCollection && unitsPermittedCollection) {
    /* XP2 assembly
    0x22865a0: add    rdi,0x298
    0x22865a7: jmp    1e52970 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    */
    throw "TODO: reconstruct 0x22865a0";
}
// XP2 pending 0x2286660
void GameCore::Definition::Building::SetValidFeatures(GameCore::Definition::FeatureReferenceCollection && validFeatures) {
    /* XP2 assembly
    0x2286660: add    rdi,0x2b0
    0x2286667: jmp    1ef0860 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>&&)@plt>
    */
    throw "TODO: reconstruct 0x2286660";
}
// XP2 pending 0x22868f0
void GameCore::Definition::Building::SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains) {
    /* XP2 assembly
    0x22868f0: add    rdi,0x2c8
    0x22868f7: jmp    1f3af90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    */
    throw "TODO: reconstruct 0x22868f0";
}
// XP2 pending 0x2286c70
void GameCore::Definition::Building::SetYieldChanges(GameCore::Definition::Building_YieldChangeReferenceCollection && yieldChanges) {
    /* XP2 assembly
    0x2286c70: add    rdi,0x2e0
    0x2286c77: jmp    1eeb960 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange>&&)@plt>
    */
    throw "TODO: reconstruct 0x2286c70";
}
// XP2 pending 0x2286ff0
void GameCore::Definition::Building::SetYieldDistrictCopyReference(GameCore::Definition::Building_YieldDistrictCopyReferenceCollection && yieldDistrictCopyReference) {
    /* XP2 assembly
    0x2286ff0: add    rdi,0x2f8
    0x2286ff7: jmp    1ede2d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldDistrictCopy>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldDistrictCopy>&&)@plt>
    */
    throw "TODO: reconstruct 0x2286ff0";
}
// XP2 pending 0x2287370
void GameCore::Definition::Building::SetYieldsPerEra(GameCore::Definition::Building_YieldPerEraReferenceCollection && yieldsPerEra) {
    /* XP2 assembly
    0x2287370: add    rdi,0x310
    0x2287377: jmp    1e926f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldPerEra>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldPerEra>&&)@plt>
    */
    throw "TODO: reconstruct 0x2287370";
}
// XP2 pending 0x231afa0
void GameCore::Definition::Building::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231afa0: push   r14
    0x231afa2: push   rbx
    0x231afa3: push   rax
    0x231afa4: mov    r14,rsi
    0x231afa7: mov    rbx,rdi
    0x231afaa: call   1ea7cd0 <GameCore::Definition::Building::GetTypeName() const@plt>
    0x231afaf: mov    rdi,rbx
    0x231afb2: mov    rsi,r14
    0x231afb5: mov    rdx,rax
    0x231afb8: add    rsp,0x8
    0x231afbc: pop    rbx
    0x231afbd: pop    r14
    0x231afbf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231afa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingAdjacentDistrictReferencePropertyBuilder
// XP2 pending 0x22845b0
const char * GameCore::Definition::BuildingAdjacentDistrictReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22845b0: lea    rax,[rip+0xbc15f4]        # 2e45bab <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xff8b>
    0x22845b7: ret
    */
    throw "TODO: reconstruct 0x22845b0";
}
// XP2 pending 0x22845e0
void GameCore::Definition::BuildingAdjacentDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::District * adjacentDistrictReference) {
    /* XP2 assembly
    0x22845e0: jmp    1e3a410 <GameCore::Definition::Building::SetAdjacentDistrictReference(GameCore::Definition::District const*)@plt>
    */
    throw "TODO: reconstruct 0x22845e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingAdjacentImprovementReferencePropertyBuilder
// XP2 pending 0x2284600
const char * GameCore::Definition::BuildingAdjacentImprovementReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284600: lea    rax,[rip+0xbc163e]        # 2e45c45 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10025>
    0x2284607: ret
    */
    throw "TODO: reconstruct 0x2284600";
}
// XP2 pending 0x2284610
void GameCore::Definition::BuildingAdjacentImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Improvement * adjacentImprovementReference) {
    /* XP2 assembly
    0x2284610: jmp    1f7c430 <GameCore::Definition::Building::SetAdjacentImprovementReference(GameCore::Definition::Improvement const*)@plt>
    */
    throw "TODO: reconstruct 0x2284610";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingAdjacentResourceReferencePropertyBuilder
// XP2 pending 0x2284630
const char * GameCore::Definition::BuildingAdjacentResourceReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284630: lea    rax,[rip+0xbc16b1]        # 2e45ce8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x100c8>
    0x2284637: ret
    */
    throw "TODO: reconstruct 0x2284630";
}
// XP2 pending 0x2284640
void GameCore::Definition::BuildingAdjacentResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Resource * adjacentResourceReference) {
    /* XP2 assembly
    0x2284640: jmp    1f2e310 <GameCore::Definition::Building::SetAdjacentResourceReference(GameCore::Definition::Resource const*)@plt>
    */
    throw "TODO: reconstruct 0x2284640";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingCitizenYieldChangesReferencePropertyBuilder
// XP2 pending 0x2284660
const char * GameCore::Definition::BuildingCitizenYieldChangesReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284660: lea    rax,[rip+0xbc171b]        # 2e45d82 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10162>
    0x2284667: ret
    */
    throw "TODO: reconstruct 0x2284660";
}
// XP2 pending 0x22846f0
void GameCore::Definition::BuildingCitizenYieldChangesReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference) {
    /* XP2 assembly
    0x22846f0: jmp    1e1a3a0 <GameCore::Definition::Building::SetCitizenYieldChangesReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_CitizenYieldChange>&&)@plt>
    */
    throw "TODO: reconstruct 0x22846f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingCityAdjacentTerrainReferencePropertyBuilder
// XP2 pending 0x22849e0
const char * GameCore::Definition::BuildingCityAdjacentTerrainReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22849e0: lea    rax,[rip+0xbc143c]        # 2e45e23 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10203>
    0x22849e7: ret
    */
    throw "TODO: reconstruct 0x22849e0";
}
// XP2 pending 0x22849f0
void GameCore::Definition::BuildingCityAdjacentTerrainReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Terrain * cityAdjacentTerrainReference) {
    /* XP2 assembly
    0x22849f0: jmp    1eaad70 <GameCore::Definition::Building::SetCityAdjacentTerrainReference(GameCore::Definition::Terrain const*)@plt>
    */
    throw "TODO: reconstruct 0x22849f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingCollectionBuilder
// XP2 pending 0x21ecd30
GameCore::Definition::Building * GameCore::Definition::BuildingCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ecd30: push   r15
    0x21ecd32: push   r14
    0x21ecd34: push   rbx
    0x21ecd35: sub    rsp,0x10
    0x21ecd39: mov    rbx,rdi
    0x21ecd3c: mov    edi,0x328
    0x21ecd41: call   1e72570 <operator new(unsigned long)@plt>
    0x21ecd46: mov    r14,rax
    0x21ecd49: xor    esi,esi
    0x21ecd4b: mov    edx,0x328
    0x21ecd50: mov    rdi,r14
    0x21ecd53: call   1f59c70 <memset@plt>
    0x21ecd58: mov    rdi,r14
    0x21ecd5b: call   1eac2f0 <GameCore::Definition::Building::Building()@plt>
    0x21ecd60: mov    rax,QWORD PTR [rbx]
    0x21ecd63: xor    esi,esi
    0x21ecd65: mov    rdi,rbx
    0x21ecd68: call   QWORD PTR [rax+0xf8]
    0x21ecd6e: mov    rdi,r14
    0x21ecd71: mov    esi,eax
    0x21ecd73: call   1e43a00 <GameCore::Definition::Building::SetDatabaseRowId(int)@plt>
    0x21ecd78: mov    rax,QWORD PTR [rbx]
    0x21ecd7b: mov    esi,0x1
    0x21ecd80: mov    rdi,rbx
    0x21ecd83: call   QWORD PTR [rax+0xf0]
    0x21ecd89: movzx  esi,al
    0x21ecd8c: mov    rdi,r14
    0x21ecd8f: call   1f75040 <GameCore::Definition::Building::SetIsAdjacentCapital(bool)@plt>
    0x21ecd94: mov    rax,QWORD PTR [rbx]
    0x21ecd97: mov    esi,0x2
    0x21ecd9c: mov    rdi,rbx
    0x21ecd9f: call   QWORD PTR [rax+0xd0]
    0x21ecda5: cmp    eax,0x5
    0x21ecda8: jne    21ecdb1
    0x21ecdaa: xor    esi,esi
    0x21ecdac: mov    rdi,r14
    0x21ecdaf: jmp    21ecdc8
    0x21ecdb1: mov    rax,QWORD PTR [rbx]
    0x21ecdb4: mov    esi,0x2
    0x21ecdb9: mov    rdi,rbx
    0x21ecdbc: call   QWORD PTR [rax+0xe8]
    0x21ecdc2: mov    rdi,r14
    0x21ecdc5: mov    rsi,rax
    0x21ecdc8: call   1f811a0 <GameCore::Definition::Building::SetAdjacentDistrict(char const*)@plt>
    0x21ecdcd: mov    rax,QWORD PTR [rbx]
    0x21ecdd0: mov    esi,0x3
    0x21ecdd5: mov    rdi,rbx
    0x21ecdd8: call   QWORD PTR [rax+0xd0]
    0x21ecdde: cmp    eax,0x5
    0x21ecde1: jne    21ecdea
    0x21ecde3: xor    esi,esi
    0x21ecde5: mov    rdi,r14
    0x21ecde8: jmp    21ece01
    0x21ecdea: mov    rax,QWORD PTR [rbx]
    0x21ecded: mov    esi,0x3
    0x21ecdf2: mov    rdi,rbx
    0x21ecdf5: call   QWORD PTR [rax+0xe8]
    0x21ecdfb: mov    rdi,r14
    0x21ecdfe: mov    rsi,rax
    0x21ece01: call   1e24a40 <GameCore::Definition::Building::SetAdjacentImprovement(char const*)@plt>
    0x21ece06: mov    rax,QWORD PTR [rbx]
    0x21ece09: mov    esi,0x4
    0x21ece0e: mov    rdi,rbx
    0x21ece11: call   QWORD PTR [rax+0xd0]
    0x21ece17: cmp    eax,0x5
    0x21ece1a: jne    21ece23
    0x21ece1c: xor    esi,esi
    0x21ece1e: mov    rdi,r14
    0x21ece21: jmp    21ece3a
    0x21ece23: mov    rax,QWORD PTR [rbx]
    0x21ece26: mov    esi,0x4
    0x21ece2b: mov    rdi,rbx
    0x21ece2e: call   QWORD PTR [rax+0xe8]
    0x21ece34: mov    rdi,r14
    0x21ece37: mov    rsi,rax
    0x21ece3a: call   1e21780 <GameCore::Definition::Building::SetAdjacentResource(char const*)@plt>
    0x21ece3f: mov    rax,QWORD PTR [rbx]
    0x21ece42: mov    esi,0x5
    0x21ece47: mov    rdi,rbx
    0x21ece4a: call   QWORD PTR [rax+0xf0]
    0x21ece50: movzx  esi,al
    0x21ece53: mov    rdi,r14
    0x21ece56: call   1ed0600 <GameCore::Definition::Building::SetIsAdjacentToMountain(bool)@plt>
    0x21ece5b: mov    rax,QWORD PTR [rbx]
    0x21ece5e: mov    esi,0x6
    0x21ece63: mov    rdi,rbx
    0x21ece66: call   QWORD PTR [rax+0xd0]
    0x21ece6c: cmp    eax,0x5
    0x21ece6f: jne    21ece78
    0x21ece71: xor    esi,esi
    0x21ece73: mov    rdi,r14
    0x21ece76: jmp    21ece8f
    0x21ece78: mov    rax,QWORD PTR [rbx]
    0x21ece7b: mov    esi,0x6
    0x21ece80: mov    rdi,rbx
    0x21ece83: call   QWORD PTR [rax+0xe8]
    0x21ece89: mov    rdi,r14
    0x21ece8c: mov    rsi,rax
    0x21ece8f: call   1e15480 <GameCore::Definition::Building::SetAdvisorType(char const*)@plt>
    0x21ece94: mov    rax,QWORD PTR [rbx]
    0x21ece97: mov    esi,0x7
    0x21ece9c: mov    rdi,rbx
    0x21ece9f: call   QWORD PTR [rax+0xf0]
    0x21ecea5: movzx  esi,al
    0x21ecea8: mov    rdi,r14
    0x21eceab: call   1f41170 <GameCore::Definition::Building::SetIsAllowsHolyCity(bool)@plt>
    0x21eceb0: mov    rax,QWORD PTR [rbx]
    0x21eceb3: mov    esi,0x8
    0x21eceb8: mov    rdi,rbx
    0x21ecebb: call   QWORD PTR [rax+0xe8]
    0x21ecec1: mov    rdi,r14
    0x21ecec4: mov    rsi,rax
    0x21ecec7: call   1e03940 <GameCore::Definition::Building::SetBuildingType(char const*)@plt>
    0x21ececc: mov    rax,QWORD PTR [rbx]
    0x21ececf: mov    esi,0x9
    0x21eced4: mov    rdi,rbx
    0x21eced7: call   QWORD PTR [rax+0xf0]
    0x21ecedd: movzx  esi,al
    0x21ecee0: mov    rdi,r14
    0x21ecee3: call   1f9f5a0 <GameCore::Definition::Building::SetIsCapital(bool)@plt>
    0x21ecee8: mov    rax,QWORD PTR [rbx]
    0x21eceeb: mov    esi,0xa
    0x21ecef0: mov    rdi,rbx
    0x21ecef3: call   QWORD PTR [rax+0xd0]
    0x21ecef9: cmp    eax,0x5
    0x21ecefc: jne    21ecf18
    0x21ecefe: mov    QWORD PTR [rsp],0x0
    0x21ecf06: lea    r15,[rsp+0x8]
    0x21ecf0b: mov    rsi,rsp
    0x21ecf0e: mov    rdi,r15
    0x21ecf11: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21ecf16: jmp    21ecf3c
    0x21ecf18: mov    rax,QWORD PTR [rbx]
    0x21ecf1b: mov    esi,0xa
    0x21ecf20: mov    rdi,rbx
    0x21ecf23: call   QWORD PTR [rax+0xf8]
    0x21ecf29: mov    DWORD PTR [rsp],eax
    0x21ecf2c: lea    r15,[rsp+0x8]
    0x21ecf31: mov    rsi,rsp
    0x21ecf34: mov    rdi,r15
    0x21ecf37: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21ecf3c: mov    rdi,r14
    0x21ecf3f: mov    rsi,r15
    0x21ecf42: call   1e915a0 <GameCore::Definition::Building::SetCitizenSlots(GameCore::Optional<int> const&)@plt>
    0x21ecf47: mov    rax,QWORD PTR [rbx]
    0x21ecf4a: mov    esi,0xb
    0x21ecf4f: mov    rdi,rbx
    0x21ecf52: call   QWORD PTR [rax+0xd0]
    0x21ecf58: cmp    eax,0x5
    0x21ecf5b: jne    21ecf64
    0x21ecf5d: xor    esi,esi
    0x21ecf5f: mov    rdi,r14
    0x21ecf62: jmp    21ecf7b
    0x21ecf64: mov    rax,QWORD PTR [rbx]
    0x21ecf67: mov    esi,0xb
    0x21ecf6c: mov    rdi,rbx
    0x21ecf6f: call   QWORD PTR [rax+0xe8]
    0x21ecf75: mov    rdi,r14
    0x21ecf78: mov    rsi,rax
    0x21ecf7b: call   1f8d5f0 <GameCore::Definition::Building::SetCityAdjacentTerrain(char const*)@plt>
    0x21ecf80: mov    rax,QWORD PTR [rbx]
    0x21ecf83: mov    esi,0xc
    0x21ecf88: mov    rdi,rbx
    0x21ecf8b: call   QWORD PTR [rax+0xd0]
    0x21ecf91: cmp    eax,0x5
    0x21ecf94: jne    21ecfb1
    0x21ecf96: mov    QWORD PTR [rsp+0x8],0x0
    0x21ecf9f: mov    r15,rsp
    0x21ecfa2: lea    rsi,[rsp+0x8]
    0x21ecfa7: mov    rdi,r15
    0x21ecfaa: call   1e68e40 <GameCore::Optional<bool>::Optional(decltype(nullptr) const&)@plt>
    0x21ecfaf: jmp    21ecfd5
    0x21ecfb1: mov    rax,QWORD PTR [rbx]
    0x21ecfb4: mov    esi,0xc
    0x21ecfb9: mov    rdi,rbx
    0x21ecfbc: call   QWORD PTR [rax+0xf0]
    0x21ecfc2: mov    BYTE PTR [rsp],al
    0x21ecfc5: lea    r15,[rsp+0x8]
    0x21ecfca: mov    rsi,rsp
    0x21ecfcd: mov    rdi,r15
    0x21ecfd0: call   1ec1840 <GameCore::Optional<bool>::Optional(bool const&)@plt>
    0x21ecfd5: mov    rdi,r14
    0x21ecfd8: mov    rsi,r15
    0x21ecfdb: call   1ee9ff0 <GameCore::Definition::Building::SetIsCoast(GameCore::Optional<bool> const&)@plt>
    0x21ecfe0: mov    rax,QWORD PTR [rbx]
    0x21ecfe3: mov    esi,0xd
    0x21ecfe8: mov    rdi,rbx
    0x21ecfeb: call   QWORD PTR [rax+0xf8]
    0x21ecff1: mov    rdi,r14
    0x21ecff4: mov    esi,eax
    0x21ecff6: call   1ebece0 <GameCore::Definition::Building::SetCost(int)@plt>
    0x21ecffb: mov    rax,QWORD PTR [rbx]
    0x21ecffe: mov    esi,0xe
    0x21ed003: mov    rdi,rbx
    0x21ed006: call   QWORD PTR [rax+0xf8]
    0x21ed00c: mov    rdi,r14
    0x21ed00f: mov    esi,eax
    0x21ed011: call   1e0d120 <GameCore::Definition::Building::SetDefenseModifier(int)@plt>
    0x21ed016: mov    rax,QWORD PTR [rbx]
    0x21ed019: mov    esi,0xf
    0x21ed01e: mov    rdi,rbx
    0x21ed021: call   QWORD PTR [rax+0xd0]
    0x21ed027: cmp    eax,0x5
    0x21ed02a: jne    21ed033
    0x21ed02c: xor    esi,esi
    0x21ed02e: mov    rdi,r14
    0x21ed031: jmp    21ed04a
    0x21ed033: mov    rax,QWORD PTR [rbx]
    0x21ed036: mov    esi,0xf
    0x21ed03b: mov    rdi,rbx
    0x21ed03e: call   QWORD PTR [rax+0xe8]
    0x21ed044: mov    rdi,r14
    0x21ed047: mov    rsi,rax
    0x21ed04a: call   1e58690 <GameCore::Definition::Building::SetDescription(char const*)@plt>
    0x21ed04f: mov    rax,QWORD PTR [rbx]
    0x21ed052: mov    esi,0x10
    0x21ed057: mov    rdi,rbx
    0x21ed05a: call   QWORD PTR [rax+0xf0]
    0x21ed060: movzx  esi,al
    0x21ed063: mov    rdi,r14
    0x21ed066: call   1eb9c60 <GameCore::Definition::Building::SetIsEnabledByReligion(bool)@plt>
    0x21ed06b: mov    rax,QWORD PTR [rbx]
    0x21ed06e: mov    esi,0x11
    0x21ed073: mov    rdi,rbx
    0x21ed076: call   QWORD PTR [rax+0xf8]
    0x21ed07c: mov    rdi,r14
    0x21ed07f: mov    esi,eax
    0x21ed081: call   1f046c0 <GameCore::Definition::Building::SetEntertainment(int)@plt>
    0x21ed086: mov    rax,QWORD PTR [rbx]
    0x21ed089: mov    esi,0x12
    0x21ed08e: mov    rdi,rbx
    0x21ed091: call   QWORD PTR [rax+0xd0]
    0x21ed097: cmp    eax,0x5
    0x21ed09a: jne    21ed0a3
    0x21ed09c: xor    esi,esi
    0x21ed09e: mov    rdi,r14
    0x21ed0a1: jmp    21ed0ba
    0x21ed0a3: mov    rax,QWORD PTR [rbx]
    0x21ed0a6: mov    esi,0x12
    0x21ed0ab: mov    rdi,rbx
    0x21ed0ae: call   QWORD PTR [rax+0xe8]
    0x21ed0b4: mov    rdi,r14
    0x21ed0b7: mov    rsi,rax
    0x21ed0ba: call   1f5d050 <GameCore::Definition::Building::SetGovernmentTierRequirement(char const*)@plt>
    0x21ed0bf: mov    rax,QWORD PTR [rbx]
    0x21ed0c2: mov    esi,0x13
    0x21ed0c7: mov    rdi,rbx
    0x21ed0ca: call   QWORD PTR [rax+0xf8]
    0x21ed0d0: mov    rdi,r14
    0x21ed0d3: mov    esi,eax
    0x21ed0d5: call   1f12740 <GameCore::Definition::Building::SetGrantFortification(int)@plt>
    0x21ed0da: mov    rax,QWORD PTR [rbx]
    0x21ed0dd: mov    esi,0x14
    0x21ed0e2: mov    rdi,rbx
    0x21ed0e5: call   QWORD PTR [rax+0xf8]
    0x21ed0eb: mov    rdi,r14
    0x21ed0ee: mov    esi,eax
    0x21ed0f0: call   1f84440 <GameCore::Definition::Building::SetHousing(int)@plt>
    0x21ed0f5: mov    rax,QWORD PTR [rbx]
    0x21ed0f8: mov    esi,0x15
    0x21ed0fd: mov    rdi,rbx
    0x21ed100: call   QWORD PTR [rax+0xf0]
    0x21ed106: movzx  esi,al
    0x21ed109: mov    rdi,r14
    0x21ed10c: call   1eef390 <GameCore::Definition::Building::SetIsInternalOnly(bool)@plt>
    0x21ed111: mov    rax,QWORD PTR [rbx]
    0x21ed114: mov    esi,0x16
    0x21ed119: mov    rdi,rbx
    0x21ed11c: call   QWORD PTR [rax+0xf0]
    0x21ed122: movzx  esi,al
    0x21ed125: mov    rdi,r14
    0x21ed128: call   1e62190 <GameCore::Definition::Building::SetIsIsWonder(bool)@plt>
    0x21ed12d: mov    rax,QWORD PTR [rbx]
    0x21ed130: mov    esi,0x17
    0x21ed135: mov    rdi,rbx
    0x21ed138: call   QWORD PTR [rax+0xf8]
    0x21ed13e: mov    rdi,r14
    0x21ed141: mov    esi,eax
    0x21ed143: call   1e73a80 <GameCore::Definition::Building::SetMaintenance(int)@plt>
    0x21ed148: mov    rax,QWORD PTR [rbx]
    0x21ed14b: mov    esi,0x18
    0x21ed150: mov    rdi,rbx
    0x21ed153: call   QWORD PTR [rax+0xf8]
    0x21ed159: mov    rdi,r14
    0x21ed15c: mov    esi,eax
    0x21ed15e: call   1f26d20 <GameCore::Definition::Building::SetMaxPlayerInstances(int)@plt>
    0x21ed163: mov    rax,QWORD PTR [rbx]
    0x21ed166: mov    esi,0x19
    0x21ed16b: mov    rdi,rbx
    0x21ed16e: call   QWORD PTR [rax+0xf8]
    0x21ed174: mov    rdi,r14
    0x21ed177: mov    esi,eax
    0x21ed179: call   1eee8f0 <GameCore::Definition::Building::SetMaxWorldInstances(int)@plt>
    0x21ed17e: mov    rax,QWORD PTR [rbx]
    0x21ed181: mov    esi,0x1a
    0x21ed186: mov    rdi,rbx
    0x21ed189: call   QWORD PTR [rax+0xf0]
    0x21ed18f: movzx  esi,al
    0x21ed192: mov    rdi,r14
    0x21ed195: call   1eb8e40 <GameCore::Definition::Building::SetIsMustBeAdjacentLand(bool)@plt>
    0x21ed19a: mov    rax,QWORD PTR [rbx]
    0x21ed19d: mov    esi,0x1b
    0x21ed1a2: mov    rdi,rbx
    0x21ed1a5: call   QWORD PTR [rax+0xf0]
    0x21ed1ab: movzx  esi,al
    0x21ed1ae: mov    rdi,r14
    0x21ed1b1: call   1e62cd0 <GameCore::Definition::Building::SetIsMustBeLake(bool)@plt>
    0x21ed1b6: mov    rax,QWORD PTR [rbx]
    0x21ed1b9: mov    esi,0x1c
    0x21ed1be: mov    rdi,rbx
    0x21ed1c1: call   QWORD PTR [rax+0xf0]
    0x21ed1c7: movzx  esi,al
    0x21ed1ca: mov    rdi,r14
    0x21ed1cd: call   1ee3830 <GameCore::Definition::Building::SetIsMustNotBeLake(bool)@plt>
    0x21ed1d2: mov    rax,QWORD PTR [rbx]
    0x21ed1d5: mov    esi,0x1d
    0x21ed1da: mov    rdi,rbx
    0x21ed1dd: call   QWORD PTR [rax+0xf0]
    0x21ed1e3: movzx  esi,al
    0x21ed1e6: mov    rdi,r14
    0x21ed1e9: call   1efa740 <GameCore::Definition::Building::SetIsMustPurchase(bool)@plt>
    0x21ed1ee: mov    rax,QWORD PTR [rbx]
    0x21ed1f1: mov    esi,0x1e
    0x21ed1f6: mov    rdi,rbx
    0x21ed1f9: call   QWORD PTR [rax+0xe8]
    0x21ed1ff: mov    rdi,r14
    0x21ed202: mov    rsi,rax
    0x21ed205: call   1e48e20 <GameCore::Definition::Building::SetName(char const*)@plt>
    0x21ed20a: mov    rax,QWORD PTR [rbx]
    0x21ed20d: mov    esi,0x1f
    0x21ed212: mov    rdi,rbx
    0x21ed215: call   QWORD PTR [rax+0xe8]
    0x21ed21b: mov    rdi,r14
    0x21ed21e: mov    rsi,rax
    0x21ed221: call   1e3c7c0 <GameCore::Definition::Building::SetObsoleteEra(char const*)@plt>
    0x21ed226: mov    rax,QWORD PTR [rbx]
    0x21ed229: mov    esi,0x20
    0x21ed22e: mov    rdi,rbx
    0x21ed231: call   QWORD PTR [rax+0xd0]
    0x21ed237: cmp    eax,0x5
    0x21ed23a: jne    21ed256
    0x21ed23c: mov    QWORD PTR [rsp],0x0
    0x21ed244: lea    r15,[rsp+0x8]
    0x21ed249: mov    rsi,rsp
    0x21ed24c: mov    rdi,r15
    0x21ed24f: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21ed254: jmp    21ed27a
    0x21ed256: mov    rax,QWORD PTR [rbx]
    0x21ed259: mov    esi,0x20
    0x21ed25e: mov    rdi,rbx
    0x21ed261: call   QWORD PTR [rax+0xf8]
    0x21ed267: mov    DWORD PTR [rsp],eax
    0x21ed26a: lea    r15,[rsp+0x8]
    0x21ed26f: mov    rsi,rsp
    0x21ed272: mov    rdi,r15
    0x21ed275: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21ed27a: mov    rdi,r14
    0x21ed27d: mov    rsi,r15
    0x21ed280: call   1f8b610 <GameCore::Definition::Building::SetOuterDefenseHitPoints(GameCore::Optional<int> const&)@plt>
    0x21ed285: mov    rax,QWORD PTR [rbx]
    0x21ed288: mov    esi,0x21
    0x21ed28d: mov    rdi,rbx
    0x21ed290: call   QWORD PTR [rax+0xf8]
    0x21ed296: mov    rdi,r14
    0x21ed299: mov    esi,eax
    0x21ed29b: call   1ed3220 <GameCore::Definition::Building::SetOuterDefenseStrength(int)@plt>
    0x21ed2a0: mov    rax,QWORD PTR [rbx]
    0x21ed2a3: mov    esi,0x22
    0x21ed2a8: mov    rdi,rbx
    0x21ed2ab: call   QWORD PTR [rax+0xd0]
    0x21ed2b1: cmp    eax,0x5
    0x21ed2b4: jne    21ed2bd
    0x21ed2b6: xor    esi,esi
    0x21ed2b8: mov    rdi,r14
    0x21ed2bb: jmp    21ed2d4
    0x21ed2bd: mov    rax,QWORD PTR [rbx]
    0x21ed2c0: mov    esi,0x22
    0x21ed2c5: mov    rdi,rbx
    0x21ed2c8: call   QWORD PTR [rax+0xe8]
    0x21ed2ce: mov    rdi,r14
    0x21ed2d1: mov    rsi,rax
    0x21ed2d4: call   1e5f880 <GameCore::Definition::Building::SetPrereqCivic(char const*)@plt>
    0x21ed2d9: mov    rax,QWORD PTR [rbx]
    0x21ed2dc: mov    esi,0x23
    0x21ed2e1: mov    rdi,rbx
    0x21ed2e4: call   QWORD PTR [rax+0xd0]
    0x21ed2ea: cmp    eax,0x5
    0x21ed2ed: jne    21ed2f6
    0x21ed2ef: xor    esi,esi
    0x21ed2f1: mov    rdi,r14
    0x21ed2f4: jmp    21ed30d
    0x21ed2f6: mov    rax,QWORD PTR [rbx]
    0x21ed2f9: mov    esi,0x23
    0x21ed2fe: mov    rdi,rbx
    0x21ed301: call   QWORD PTR [rax+0xe8]
    0x21ed307: mov    rdi,r14
    0x21ed30a: mov    rsi,rax
    0x21ed30d: call   1e10d60 <GameCore::Definition::Building::SetPrereqDistrict(char const*)@plt>
    0x21ed312: mov    rax,QWORD PTR [rbx]
    0x21ed315: mov    esi,0x24
    0x21ed31a: mov    rdi,rbx
    0x21ed31d: call   QWORD PTR [rax+0xd0]
    0x21ed323: cmp    eax,0x5
    0x21ed326: jne    21ed32f
    0x21ed328: xor    esi,esi
    0x21ed32a: mov    rdi,r14
    0x21ed32d: jmp    21ed346
    0x21ed32f: mov    rax,QWORD PTR [rbx]
    0x21ed332: mov    esi,0x24
    0x21ed337: mov    rdi,rbx
    0x21ed33a: call   QWORD PTR [rax+0xe8]
    0x21ed340: mov    rdi,r14
    0x21ed343: mov    rsi,rax
    0x21ed346: call   1eef140 <GameCore::Definition::Building::SetPrereqTech(char const*)@plt>
    0x21ed34b: mov    rax,QWORD PTR [rbx]
    0x21ed34e: mov    esi,0x25
    0x21ed353: mov    rdi,rbx
    0x21ed356: call   QWORD PTR [rax+0xd0]
    0x21ed35c: cmp    eax,0x5
    0x21ed35f: jne    21ed368
    0x21ed361: xor    esi,esi
    0x21ed363: mov    rdi,r14
    0x21ed366: jmp    21ed37f
    0x21ed368: mov    rax,QWORD PTR [rbx]
    0x21ed36b: mov    esi,0x25
    0x21ed370: mov    rdi,rbx
    0x21ed373: call   QWORD PTR [rax+0xe8]
    0x21ed379: mov    rdi,r14
    0x21ed37c: mov    rsi,rax
    0x21ed37f: call   1e7c620 <GameCore::Definition::Building::SetPurchaseYield(char const*)@plt>
    0x21ed384: mov    rax,QWORD PTR [rbx]
    0x21ed387: mov    esi,0x26
    0x21ed38c: mov    rdi,rbx
    0x21ed38f: call   QWORD PTR [rax+0xd0]
    0x21ed395: cmp    eax,0x5
    0x21ed398: jne    21ed3a1
    0x21ed39a: xor    esi,esi
    0x21ed39c: mov    rdi,r14
    0x21ed39f: jmp    21ed3b8
    0x21ed3a1: mov    rax,QWORD PTR [rbx]
    0x21ed3a4: mov    esi,0x26
    0x21ed3a9: mov    rdi,rbx
    0x21ed3ac: call   QWORD PTR [rax+0xe8]
    0x21ed3b2: mov    rdi,r14
    0x21ed3b5: mov    rsi,rax
    0x21ed3b8: call   1e5d2e0 <GameCore::Definition::Building::SetQuote(char const*)@plt>
    0x21ed3bd: mov    rax,QWORD PTR [rbx]
    0x21ed3c0: mov    esi,0x27
    0x21ed3c5: mov    rdi,rbx
    0x21ed3c8: call   QWORD PTR [rax+0xd0]
    0x21ed3ce: cmp    eax,0x5
    0x21ed3d1: jne    21ed3da
    0x21ed3d3: xor    esi,esi
    0x21ed3d5: mov    rdi,r14
    0x21ed3d8: jmp    21ed3f1
    0x21ed3da: mov    rax,QWORD PTR [rbx]
    0x21ed3dd: mov    esi,0x27
    0x21ed3e2: mov    rdi,rbx
    0x21ed3e5: call   QWORD PTR [rax+0xe8]
    0x21ed3eb: mov    rdi,r14
    0x21ed3ee: mov    rsi,rax
    0x21ed3f1: call   1e25f70 <GameCore::Definition::Building::SetQuoteAudio(char const*)@plt>
    0x21ed3f6: mov    rax,QWORD PTR [rbx]
    0x21ed3f9: mov    esi,0x28
    0x21ed3fe: mov    rdi,rbx
    0x21ed401: call   QWORD PTR [rax+0xf8]
    0x21ed407: mov    rdi,r14
    0x21ed40a: mov    esi,eax
    0x21ed40c: call   1e58830 <GameCore::Definition::Building::SetRegionalRange(int)@plt>
    0x21ed411: mov    rax,QWORD PTR [rbx]
    0x21ed414: mov    esi,0x29
    0x21ed419: mov    rdi,rbx
    0x21ed41c: call   QWORD PTR [rax+0xf0]
    0x21ed422: movzx  esi,al
    0x21ed425: mov    rdi,r14
    0x21ed428: call   1ee7830 <GameCore::Definition::Building::SetIsRequiresAdjacentRiver(bool)@plt>
    0x21ed42d: mov    rax,QWORD PTR [rbx]
    0x21ed430: mov    esi,0x2a
    0x21ed435: mov    rdi,rbx
    0x21ed438: call   QWORD PTR [rax+0xf0]
    0x21ed43e: movzx  esi,al
    0x21ed441: mov    rdi,r14
    0x21ed444: call   1e96630 <GameCore::Definition::Building::SetIsRequiresPlacement(bool)@plt>
    0x21ed449: mov    rax,QWORD PTR [rbx]
    0x21ed44c: mov    esi,0x2b
    0x21ed451: mov    rdi,rbx
    0x21ed454: call   QWORD PTR [rax+0xf0]
    0x21ed45a: movzx  esi,al
    0x21ed45d: mov    rdi,r14
    0x21ed460: call   1f2b620 <GameCore::Definition::Building::SetIsRequiresReligion(bool)@plt>
    0x21ed465: mov    rax,QWORD PTR [rbx]
    0x21ed468: mov    esi,0x2c
    0x21ed46d: mov    rdi,rbx
    0x21ed470: call   QWORD PTR [rax+0xf0]
    0x21ed476: movzx  esi,al
    0x21ed479: mov    rdi,r14
    0x21ed47c: call   1f4ed80 <GameCore::Definition::Building::SetIsRequiresRiver(bool)@plt>
    0x21ed481: mov    rax,QWORD PTR [rbx]
    0x21ed484: mov    esi,0x2d
    0x21ed489: mov    rdi,rbx
    0x21ed48c: call   QWORD PTR [rax+0xd0]
    0x21ed492: cmp    eax,0x5
    0x21ed495: jne    21ed49e
    0x21ed497: xor    esi,esi
    0x21ed499: mov    rdi,r14
    0x21ed49c: jmp    21ed4b5
    0x21ed49e: mov    rax,QWORD PTR [rbx]
    0x21ed4a1: mov    esi,0x2d
    0x21ed4a6: mov    rdi,rbx
    0x21ed4a9: call   QWORD PTR [rax+0xe8]
    0x21ed4af: mov    rdi,r14
    0x21ed4b2: mov    rsi,rax
    0x21ed4b5: call   1f0d4c0 <GameCore::Definition::Building::SetTraitType(char const*)@plt>
    0x21ed4ba: mov    rax,QWORD PTR [rbx]
    0x21ed4bd: mov    esi,0x2e
    0x21ed4c2: mov    rdi,rbx
    0x21ed4c5: call   QWORD PTR [rax+0xd0]
    0x21ed4cb: cmp    eax,0x5
    0x21ed4ce: jne    21ed4eb
    0x21ed4d0: mov    QWORD PTR [rsp+0x8],0x0
    0x21ed4d9: mov    rbx,rsp
    0x21ed4dc: lea    rsi,[rsp+0x8]
    0x21ed4e1: mov    rdi,rbx
    0x21ed4e4: call   1e68e40 <GameCore::Optional<bool>::Optional(decltype(nullptr) const&)@plt>
    0x21ed4e9: jmp    21ed50f
    0x21ed4eb: mov    rax,QWORD PTR [rbx]
    0x21ed4ee: mov    esi,0x2e
    0x21ed4f3: mov    rdi,rbx
    0x21ed4f6: call   QWORD PTR [rax+0xf0]
    0x21ed4fc: mov    BYTE PTR [rsp],al
    0x21ed4ff: lea    rbx,[rsp+0x8]
    0x21ed504: mov    rsi,rsp
    0x21ed507: mov    rdi,rbx
    0x21ed50a: call   1ec1840 <GameCore::Optional<bool>::Optional(bool const&)@plt>
    0x21ed50f: mov    rdi,r14
    0x21ed512: mov    rsi,rbx
    0x21ed515: call   1f61f20 <GameCore::Definition::Building::SetIsUnlocksGovernmentPolicy(GameCore::Optional<bool> const&)@plt>
    0x21ed51a: mov    rax,r14
    0x21ed51d: add    rsp,0x10
    0x21ed521: pop    rbx
    0x21ed522: pop    r14
    0x21ed524: pop    r15
    0x21ed526: ret
    0x21ed527: mov    rbx,rax
    0x21ed52a: mov    rdi,r14
    0x21ed52d: call   1e79f60 <operator delete(void*)@plt>
    0x21ed532: mov    rdi,rbx
    0x21ed535: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ecd30";
}
// XP2 pending 0x21ed540
const char * GameCore::Definition::BuildingCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ed540: lea    rax,[rip+0xc49b6e]        # 2e370b5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1495>
    0x21ed547: ret
    */
    throw "TODO: reconstruct 0x21ed540";
}
// XP2 pending 0x21ed550
const char * GameCore::Definition::BuildingCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ed550: lea    rax,[rip+0xc49b7d]        # 2e370d4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x14b4>
    0x21ed557: ret
    */
    throw "TODO: reconstruct 0x21ed550";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingDependentBuildingCollectionPropertyBuilder
// XP2 pending 0x2284a10
const char * GameCore::Definition::BuildingDependentBuildingCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284a10: lea    rax,[rip+0xbc14a7]        # 2e45ebe <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1029e>
    0x2284a17: ret
    */
    throw "TODO: reconstruct 0x2284a10";
}
// XP2 pending 0x2284a50
void GameCore::Definition::BuildingDependentBuildingCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::BuildingReferenceCollection && dependentBuildingCollection) {
    /* XP2 assembly
    0x2284a50: jmp    1f92430 <GameCore::Definition::Building::SetDependentBuildingCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    */
    throw "TODO: reconstruct 0x2284a50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingGreatPersonPointsReferencePropertyBuilder
// XP2 pending 0x2284d30
const char * GameCore::Definition::BuildingGreatPersonPointsReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284d30: lea    rax,[rip+0xbc1259]        # 2e45f90 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10370>
    0x2284d37: ret
    */
    throw "TODO: reconstruct 0x2284d30";
}
// XP2 pending 0x2284dc0
void GameCore::Definition::BuildingGreatPersonPointsReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_GreatPersonPointReferenceCollection && greatPersonPointsReference) {
    /* XP2 assembly
    0x2284dc0: jmp    1eed240 <GameCore::Definition::Building::SetGreatPersonPointsReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatPersonPoint>&&)@plt>
    */
    throw "TODO: reconstruct 0x2284dc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingGreatWorkCollectionPropertyBuilder
// XP2 pending 0x22850b0
const char * GameCore::Definition::BuildingGreatWorkCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22850b0: lea    rax,[rip+0xbc0f78]        # 2e4602f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1040f>
    0x22850b7: ret
    */
    throw "TODO: reconstruct 0x22850b0";
}
// XP2 pending 0x2285140
void GameCore::Definition::BuildingGreatWorkCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_GreatWorkReferenceCollection && greatWorkCollection) {
    /* XP2 assembly
    0x2285140: jmp    1ec6c50 <GameCore::Definition::Building::SetGreatWorkCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork>&&)@plt>
    */
    throw "TODO: reconstruct 0x2285140";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingMutuallyExclusiveBuildingReferencePropertyBuilder
// XP2 pending 0x2285430
const char * GameCore::Definition::BuildingMutuallyExclusiveBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2285430: lea    rax,[rip+0xbc0c90]        # 2e460c7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x104a7>
    0x2285437: ret
    */
    throw "TODO: reconstruct 0x2285430";
}
// XP2 pending 0x22854c0
void GameCore::Definition::BuildingMutuallyExclusiveBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::MutuallyExclusiveBuildingReferenceCollection && mutuallyExclusiveBuildingReference) {
    /* XP2 assembly
    0x22854c0: jmp    1eba980 <GameCore::Definition::Building::SetMutuallyExclusiveBuildingReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding>&&)@plt>
    */
    throw "TODO: reconstruct 0x22854c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingPrereqBuildingCollectionPropertyBuilder
// XP2 pending 0x22857b0
const char * GameCore::Definition::BuildingPrereqBuildingCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22857b0: lea    rax,[rip+0xbc09ab]        # 2e46162 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10542>
    0x22857b7: ret
    */
    throw "TODO: reconstruct 0x22857b0";
}
// XP2 pending 0x22857c0
void GameCore::Definition::BuildingPrereqBuildingCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::BuildingReferenceCollection && prereqBuildingCollection) {
    /* XP2 assembly
    0x22857c0: jmp    1f52c40 <GameCore::Definition::Building::SetPrereqBuildingCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    */
    throw "TODO: reconstruct 0x22857c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingPrereqCivicReferencePropertyBuilder
// XP2 pending 0x22857e0
const char * GameCore::Definition::BuildingPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22857e0: lea    rax,[rip+0xbc0a4d]        # 2e46234 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10614>
    0x22857e7: ret
    */
    throw "TODO: reconstruct 0x22857e0";
}
// XP2 pending 0x22857f0
void GameCore::Definition::BuildingPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x22857f0: jmp    1faa040 <GameCore::Definition::Building::SetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    throw "TODO: reconstruct 0x22857f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingPrereqDistrictReferencePropertyBuilder
// XP2 pending 0x2285810
const char * GameCore::Definition::BuildingPrereqDistrictReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2285810: lea    rax,[rip+0xbc0aac]        # 2e462c3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x106a3>
    0x2285817: ret
    */
    throw "TODO: reconstruct 0x2285810";
}
// XP2 pending 0x2285820
void GameCore::Definition::BuildingPrereqDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::District * prereqDistrictReference) {
    /* XP2 assembly
    0x2285820: jmp    1ed88c0 <GameCore::Definition::Building::SetPrereqDistrictReference(GameCore::Definition::District const*)@plt>
    */
    throw "TODO: reconstruct 0x2285820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingPrereqTechReferencePropertyBuilder
// XP2 pending 0x2285840
const char * GameCore::Definition::BuildingPrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2285840: lea    rax,[rip+0xbc0b14]        # 2e4635b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1073b>
    0x2285847: ret
    */
    throw "TODO: reconstruct 0x2285840";
}
// XP2 pending 0x2285850
void GameCore::Definition::BuildingPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2285850: jmp    1e841f0 <GameCore::Definition::Building::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    throw "TODO: reconstruct 0x2285850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingPurchaseYieldReferencePropertyBuilder
// XP2 pending 0x2285870
const char * GameCore::Definition::BuildingPurchaseYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2285870: lea    rax,[rip+0xbc0b7d]        # 2e463f4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x107d4>
    0x2285877: ret
    */
    throw "TODO: reconstruct 0x2285870";
}
// XP2 pending 0x2285880
void GameCore::Definition::BuildingPurchaseYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Yield * purchaseYieldReference) {
    /* XP2 assembly
    0x2285880: jmp    1f9dab0 <GameCore::Definition::Building::SetPurchaseYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    throw "TODO: reconstruct 0x2285880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingReplacedByCollectionPropertyBuilder
// XP2 pending 0x22858a0
const char * GameCore::Definition::BuildingReplacedByCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22858a0: lea    rax,[rip+0xbc0bde]        # 2e46485 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10865>
    0x22858a7: ret
    */
    throw "TODO: reconstruct 0x22858a0";
}
// XP2 pending 0x2285930
void GameCore::Definition::BuildingReplacedByCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::BuildingReplaceReferenceCollection && replacedByCollection) {
    /* XP2 assembly
    0x2285930: jmp    1ed7e40 <GameCore::Definition::Building::SetReplacedByCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>&&)@plt>
    */
    throw "TODO: reconstruct 0x2285930";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingReplacesCollectionPropertyBuilder
// XP2 pending 0x2285c20
const char * GameCore::Definition::BuildingReplacesCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2285c20: lea    rax,[rip+0xbc08fb]        # 2e46522 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10902>
    0x2285c27: ret
    */
    throw "TODO: reconstruct 0x2285c20";
}
// XP2 pending 0x2285c30
void GameCore::Definition::BuildingReplacesCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::BuildingReplaceReferenceCollection && replacesCollection) {
    /* XP2 assembly
    0x2285c30: jmp    1e26a20 <GameCore::Definition::Building::SetReplacesCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>&&)@plt>
    */
    throw "TODO: reconstruct 0x2285c30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingRequiredFeaturesPropertyBuilder
// XP2 pending 0x2285c50
const char * GameCore::Definition::BuildingRequiredFeaturesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2285c50: lea    rax,[rip+0xbc0969]        # 2e465c0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x109a0>
    0x2285c57: ret
    */
    throw "TODO: reconstruct 0x2285c50";
}
// XP2 pending 0x2285c90
void GameCore::Definition::BuildingRequiredFeaturesPropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::FeatureReferenceCollection && requiredFeatures) {
    /* XP2 assembly
    0x2285c90: jmp    1f984d0 <GameCore::Definition::Building::SetRequiredFeatures(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>&&)@plt>
    */
    throw "TODO: reconstruct 0x2285c90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingStartingBuildingCollectionPropertyBuilder
// XP2 pending 0x2285f70
const char * GameCore::Definition::BuildingStartingBuildingCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2285f70: lea    rax,[rip+0xbc0724]        # 2e4669b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10a7b>
    0x2285f77: ret
    */
    throw "TODO: reconstruct 0x2285f70";
}
// XP2 pending 0x2286000
void GameCore::Definition::BuildingStartingBuildingCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection) {
    /* XP2 assembly
    0x2286000: jmp    1e3bc90 <GameCore::Definition::Building::SetStartingBuildingCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>&&)@plt>
    */
    throw "TODO: reconstruct 0x2286000";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingTraitReferencePropertyBuilder
// XP2 pending 0x22862f0
const char * GameCore::Definition::BuildingTraitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22862f0: lea    rax,[rip+0xbc0436]        # 2e4672d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10b0d>
    0x22862f7: ret
    */
    throw "TODO: reconstruct 0x22862f0";
}
// XP2 pending 0x2286300
void GameCore::Definition::BuildingTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Trait * traitReference) {
    /* XP2 assembly
    0x2286300: jmp    1fb5330 <GameCore::Definition::Building::SetTraitReference(GameCore::Definition::Trait const*)@plt>
    */
    throw "TODO: reconstruct 0x2286300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingUnitsPermittedCollectionPropertyBuilder
// XP2 pending 0x2286320
const char * GameCore::Definition::BuildingUnitsPermittedCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2286320: lea    rax,[rip+0xbc0493]        # 2e467ba <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10b9a>
    0x2286327: ret
    */
    throw "TODO: reconstruct 0x2286320";
}
// XP2 pending 0x2286360
void GameCore::Definition::BuildingUnitsPermittedCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::UnitReferenceCollection && unitsPermittedCollection) {
    /* XP2 assembly
    0x2286360: jmp    1f77470 <GameCore::Definition::Building::SetUnitsPermittedCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    */
    throw "TODO: reconstruct 0x2286360";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingValidFeaturesPropertyBuilder
// XP2 pending 0x2286640
const char * GameCore::Definition::BuildingValidFeaturesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2286640: lea    rax,[rip+0xbc023e]        # 2e46885 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10c65>
    0x2286647: ret
    */
    throw "TODO: reconstruct 0x2286640";
}
// XP2 pending 0x2286650
void GameCore::Definition::BuildingValidFeaturesPropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::FeatureReferenceCollection && validFeatures) {
    /* XP2 assembly
    0x2286650: jmp    1f78f10 <GameCore::Definition::Building::SetValidFeatures(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>&&)@plt>
    */
    throw "TODO: reconstruct 0x2286650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingValidTerrainsPropertyBuilder
// XP2 pending 0x2286670
const char * GameCore::Definition::BuildingValidTerrainsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2286670: lea    rax,[rip+0xbc02e6]        # 2e4695d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10d3d>
    0x2286677: ret
    */
    throw "TODO: reconstruct 0x2286670";
}
// XP2 pending 0x22866b0
void GameCore::Definition::BuildingValidTerrainsPropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::TerrainReferenceCollection && validTerrains) {
    /* XP2 assembly
    0x22866b0: jmp    1edaac0 <GameCore::Definition::Building::SetValidTerrains(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    */
    throw "TODO: reconstruct 0x22866b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingYieldChangesPropertyBuilder
// XP2 pending 0x2286990
const char * GameCore::Definition::BuildingYieldChangesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2286990: lea    rax,[rip+0xbc009e]        # 2e46a35 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10e15>
    0x2286997: ret
    */
    throw "TODO: reconstruct 0x2286990";
}
// XP2 pending 0x2286a20
void GameCore::Definition::BuildingYieldChangesPropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_YieldChangeReferenceCollection && yieldChanges) {
    /* XP2 assembly
    0x2286a20: jmp    1e6fbc0 <GameCore::Definition::Building::SetYieldChanges(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange>&&)@plt>
    */
    throw "TODO: reconstruct 0x2286a20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingYieldDistrictCopyReferencePropertyBuilder
// XP2 pending 0x2286d10
const char * GameCore::Definition::BuildingYieldDistrictCopyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2286d10: lea    rax,[rip+0xbbfdb8]        # 2e46acf <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10eaf>
    0x2286d17: ret
    */
    throw "TODO: reconstruct 0x2286d10";
}
// XP2 pending 0x2286da0
void GameCore::Definition::BuildingYieldDistrictCopyReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_YieldDistrictCopyReferenceCollection && yieldDistrictCopyReference) {
    /* XP2 assembly
    0x2286da0: jmp    1ed83f0 <GameCore::Definition::Building::SetYieldDistrictCopyReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldDistrictCopy>&&)@plt>
    */
    throw "TODO: reconstruct 0x2286da0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingYieldsPerEraPropertyBuilder
// XP2 pending 0x2287090
const char * GameCore::Definition::BuildingYieldsPerEraPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287090: lea    rax,[rip+0xbbfad9]        # 2e46b70 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10f50>
    0x2287097: ret
    */
    throw "TODO: reconstruct 0x2287090";
}
// XP2 pending 0x2287120
void GameCore::Definition::BuildingYieldsPerEraPropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_YieldPerEraReferenceCollection && yieldsPerEra) {
    /* XP2 assembly
    0x2287120: jmp    1f1f3d0 <GameCore::Definition::Building::SetYieldsPerEra(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldPerEra>&&)@plt>
    */
    throw "TODO: reconstruct 0x2287120";
}
#endif // XP2 scaffold
