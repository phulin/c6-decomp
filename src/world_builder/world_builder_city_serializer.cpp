
#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::Serializer
// XP2 pending 0x2d5c1c0
bool GameCore::WorldBuilder::City::Serializer::Write(GameCore::WorldBuilder::IDatabasePtr pkDatabase) {
    /* XP2 assembly
    0x2d5c1c0: push   rbp
    0x2d5c1c1: push   r15
    0x2d5c1c3: push   r14
    0x2d5c1c5: push   r13
    0x2d5c1c7: push   r12
    0x2d5c1c9: push   rbx
    0x2d5c1ca: sub    rsp,0x18
    0x2d5c1ce: call   1e6c0d0 <GameCore::WorldBuilder::City::InitializeWriteQueries(Database::IDatabaseConnection1*)@plt>
    0x2d5c1d3: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d5c1d8: mov    rdi,rax
    0x2d5c1db: call   1ead430 <GameCore::Player::Manager::GetWasEverAlive() const@plt>
    0x2d5c1e0: mov    rbx,rax
    0x2d5c1e3: mov    rdi,rbx
    0x2d5c1e6: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2d5c1eb: mov    r15,rax
    0x2d5c1ee: mov    rdi,rbx
    0x2d5c1f1: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2d5c1f6: mov    r14,rax
    0x2d5c1f9: cmp    r15,r14
    0x2d5c1fc: je     2d5c301
    0x2d5c202: lea    rbx,[rsp+0x10]
    0x2d5c207: lea    r12,[rsp+0x8]
    0x2d5c20c: nop    DWORD PTR [rax+0x0]
    0x2d5c210: mov    r13,QWORD PTR [r15]
    0x2d5c213: mov    rdi,r13
    0x2d5c216: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2d5c21b: mov    rdi,r13
    0x2d5c21e: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2d5c223: mov    rbp,rax
    0x2d5c226: mov    rdi,rbp
    0x2d5c229: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x2d5c22e: mov    QWORD PTR [rsp+0x10],rax
    0x2d5c233: jmp    2d5c278
    0x2d5c235: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d5c240: mov    rdi,rbx
    0x2d5c243: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2d5c248: mov    rsi,rax
    0x2d5c24b: call   1eef900 <GameCore::WorldBuilder::City::WriteCity(Database::IDatabaseConnection1*, GameCore::City::Instance const&)@plt>
    0x2d5c250: mov    rdi,rbx
    0x2d5c253: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2d5c258: mov    rsi,rax
    0x2d5c25b: call   1e371d0 <GameCore::WorldBuilder::City::WriteCityBuildings(Database::IDatabaseConnection1*, GameCore::City::Instance const&)@plt>
    0x2d5c260: mov    rdi,rbx
    0x2d5c263: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2d5c268: mov    rsi,rax
    0x2d5c26b: call   1f2b630 <GameCore::WorldBuilder::City::WriteCityAttributes(Database::IDatabaseConnection1*, GameCore::City::Instance const&)@plt>
    0x2d5c270: mov    rdi,rbx
    0x2d5c273: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2d5c278: mov    rdi,rbp
    0x2d5c27b: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x2d5c280: mov    QWORD PTR [rsp+0x8],rax
    0x2d5c285: mov    rdi,rbx
    0x2d5c288: mov    rsi,r12
    0x2d5c28b: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2d5c290: test   al,al
    0x2d5c292: jne    2d5c240
    0x2d5c294: mov    rdi,r13
    0x2d5c297: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x2d5c29c: mov    rbp,rax
    0x2d5c29f: mov    rdi,rbp
    0x2d5c2a2: call   1e6ffc0 <GameCore::Player::Districts::Begin() const@plt>
    0x2d5c2a7: mov    QWORD PTR [rsp+0x10],rax
    0x2d5c2ac: jmp    2d5c2d8
    0x2d5c2ae: xchg   ax,ax
    0x2d5c2b0: mov    rdi,rbx
    0x2d5c2b3: call   1e339d0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2d5c2b8: mov    rsi,rax
    0x2d5c2bb: call   1f5e3f0 <GameCore::WorldBuilder::City::WriteDistrict(Database::IDatabaseConnection1*, GameCore::District::Instance const&)@plt>
    0x2d5c2c0: mov    rdi,rbx
    0x2d5c2c3: call   1e339d0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2d5c2c8: mov    rsi,rax
    0x2d5c2cb: call   1e73250 <GameCore::WorldBuilder::City::WriteDistrictAttributes(Database::IDatabaseConnection1*, GameCore::District::Instance const&)@plt>
    0x2d5c2d0: mov    rdi,rbx
    0x2d5c2d3: call   1ee88e0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2d5c2d8: mov    rdi,rbp
    0x2d5c2db: call   1e65640 <GameCore::Player::Districts::End() const@plt>
    0x2d5c2e0: mov    QWORD PTR [rsp+0x8],rax
    0x2d5c2e5: mov    rdi,rbx
    0x2d5c2e8: mov    rsi,r12
    0x2d5c2eb: call   1f19e70 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2d5c2f0: test   al,al
    0x2d5c2f2: jne    2d5c2b0
    0x2d5c2f4: add    r15,0x8
    0x2d5c2f8: cmp    r15,r14
    0x2d5c2fb: jne    2d5c210
    0x2d5c301: call   1ef2c90 <GameCore::WorldBuilder::City::UninitializeWriteQueries()@plt>
    0x2d5c306: mov    al,0x1
    0x2d5c308: add    rsp,0x18
    0x2d5c30c: pop    rbx
    0x2d5c30d: pop    r12
    0x2d5c30f: pop    r13
    0x2d5c311: pop    r14
    0x2d5c313: pop    r15
    0x2d5c315: pop    rbp
    0x2d5c316: ret
    */
    throw "TODO: reconstruct 0x2d5c1c0";
}
// XP2 pending 0x2d5c6a0
bool GameCore::WorldBuilder::City::Serializer::Read(GameCore::WorldBuilder::IDatabasePtr pkDatabase) {
    /* XP2 assembly
    0x2d5c6a0: push   rbp
    0x2d5c6a1: push   r15
    0x2d5c6a3: push   r14
    0x2d5c6a5: push   r13
    0x2d5c6a7: push   r12
    0x2d5c6a9: push   rbx
    0x2d5c6aa: sub    rsp,0x48
    0x2d5c6ae: mov    rbx,rdi
    0x2d5c6b1: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d5c6b6: mov    r13,rax
    0x2d5c6b9: mov    rdi,r13
    0x2d5c6bc: call   1e1aa60 <GameCore::Player::Manager::Initialize()@plt>
    0x2d5c6c1: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d5c6c6: mov    r14,rax
    0x2d5c6c9: mov    rax,QWORD PTR [rbx]
    0x2d5c6cc: lea    rsi,[rip+0x22d0e1]        # 2f897b4 <typeinfo name for std::__1::default_delete<GameCore::WorldBuilder::City::CommandCreate>+0x1e4>
    0x2d5c6d3: mov    edx,0xffffffff
    0x2d5c6d8: mov    QWORD PTR [rsp+0x10],rbx
    0x2d5c6dd: mov    rdi,rbx
    0x2d5c6e0: call   QWORD PTR [rax+0x18]
    0x2d5c6e3: mov    rbx,rax
    0x2d5c6e6: lea    r12,[rsp+0x18]
    0x2d5c6eb: mov    QWORD PTR [rsp+0x8],r14
    0x2d5c6f0: jmp    2d5c700
    0x2d5c6f2: mov    rdi,rbp
    0x2d5c6f5: call   1eb3e30 <GameCore::City::InitializationParameters::~InitializationParameters()@plt>
    0x2d5c6fa: mov    r14,QWORD PTR [rsp+0x8]
    0x2d5c6ff: nop
    0x2d5c700: mov    rax,QWORD PTR [rbx]
    0x2d5c703: mov    rdi,rbx
    0x2d5c706: call   QWORD PTR [rax+0x20]
    0x2d5c709: test   al,al
    0x2d5c70b: je     2d5c7df
    0x2d5c711: mov    rax,QWORD PTR [rbx]
    0x2d5c714: xor    esi,esi
    0x2d5c716: mov    rdi,rbx
    0x2d5c719: call   QWORD PTR [rax+0xf8]
    0x2d5c71f: mov    edi,eax
    0x2d5c721: call   1e4fdd0 <GameCore::WorldBuilder::Player::Serializer::SerializedIDToPlayerID(int)@plt>
    0x2d5c726: mov    ebp,eax
    0x2d5c728: mov    rdi,r13
    0x2d5c72b: mov    esi,ebp
    0x2d5c72d: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2d5c732: test   al,al
    0x2d5c734: je     2d5c700
    0x2d5c736: mov    rdi,r13
    0x2d5c739: mov    esi,ebp
    0x2d5c73b: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d5c740: mov    r15,rax
    0x2d5c743: mov    rax,QWORD PTR [rbx]
    0x2d5c746: mov    esi,0x1
    0x2d5c74b: mov    rdi,rbx
    0x2d5c74e: call   QWORD PTR [rax+0xf8]
    0x2d5c754: mov    rdi,r12
    0x2d5c757: mov    rsi,r14
    0x2d5c75a: mov    edx,eax
    0x2d5c75c: call   1e36b60 <GameCore::Map::IInstance::GetPlotXY(int) const@plt>
    0x2d5c761: mov    rdi,r12
    0x2d5c764: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d5c769: test   al,al
    0x2d5c76b: je     2d5c700
    0x2d5c76d: mov    rax,QWORD PTR [rbx]
    0x2d5c770: mov    esi,0x2
    0x2d5c775: mov    rdi,rbx
    0x2d5c778: call   QWORD PTR [rax+0xe8]
    0x2d5c77e: mov    r14,rax
    0x2d5c781: lea    rbp,[rsp+0x28]
    0x2d5c786: mov    rdi,rbp
    0x2d5c789: call   1e4db30 <GameCore::City::InitializationParameters::InitializationParameters()@plt>
    0x2d5c78e: test   r14,r14
    0x2d5c791: je     2d5c7a6
    0x2d5c793: cmp    BYTE PTR [r14],0x0
    0x2d5c797: je     2d5c7a6
    0x2d5c799: lea    rdi,[rsp+0x38]
    0x2d5c79e: mov    rsi,r14
    0x2d5c7a1: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2d5c7a6: lea    r14,[rsp+0x20]
    0x2d5c7ab: mov    rdi,r14
    0x2d5c7ae: call   1e24240 <GameCore::City::Placement::Parameters::Parameters()@plt>
    0x2d5c7b3: mov    rax,QWORD PTR [rsp+0x18]
    0x2d5c7b8: mov    QWORD PTR [rsp+0x20],rax
    0x2d5c7bd: mov    rdi,r15
    0x2d5c7c0: call   1f4d190 <GameCore::Player::Instance::EditCities()@plt>
    0x2d5c7c5: xor    ecx,ecx
    0x2d5c7c7: mov    rdi,rax
    0x2d5c7ca: lea    rbp,[rsp+0x28]
    0x2d5c7cf: mov    rsi,rbp
    0x2d5c7d2: mov    rdx,r14
    0x2d5c7d5: call   1e2a5a0 <GameCore::Player::Cities::Create(GameCore::City::InitializationParameters const&, GameCore::City::Placement::Parameters const&, bool)@plt>
    0x2d5c7da: jmp    2d5c6f2
    0x2d5c7df: mov    rdi,rbx
    0x2d5c7e2: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d5c7e7: mov    rbx,QWORD PTR [rsp+0x10]
    0x2d5c7ec: mov    rdi,rbx
    0x2d5c7ef: call   1e79e30 <GameCore::WorldBuilder::Map::Serializer::ReadCityOwnership(Database::IDatabaseConnection1*)@plt>
    0x2d5c7f4: mov    rax,QWORD PTR [rbx]
    0x2d5c7f7: lea    rsi,[rip+0x22cfea]        # 2f897e8 <typeinfo name for std::__1::default_delete<GameCore::WorldBuilder::City::CommandCreate>+0x218>
    0x2d5c7fe: mov    edx,0xffffffff
    0x2d5c803: mov    rdi,rbx
    0x2d5c806: call   QWORD PTR [rax+0x18]
    0x2d5c809: mov    r15,rax
    0x2d5c80c: lea    r14,[rsp+0x28]
    0x2d5c811: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d5c820: mov    rax,QWORD PTR [r15]
    0x2d5c823: mov    rdi,r15
    0x2d5c826: call   QWORD PTR [rax+0x20]
    0x2d5c829: test   al,al
    0x2d5c82b: je     2d5c911
    0x2d5c831: mov    rax,QWORD PTR [r15]
    0x2d5c834: xor    esi,esi
    0x2d5c836: mov    rdi,r15
    0x2d5c839: call   QWORD PTR [rax+0xf8]
    0x2d5c83f: mov    edi,eax
    0x2d5c841: call   1f7d780 <GameCore::WorldBuilder::City::Serializer::SerializedIDToCityInstance(int)@plt>
    0x2d5c846: mov    rbp,rax
    0x2d5c849: test   rbp,rbp
    0x2d5c84c: je     2d5c820
    0x2d5c84e: mov    rax,QWORD PTR [r15]
    0x2d5c851: mov    esi,0x1
    0x2d5c856: mov    rdi,r15
    0x2d5c859: call   QWORD PTR [rax+0xf8]
    0x2d5c85f: mov    r12d,eax
    0x2d5c862: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d5c867: mov    rbx,rax
    0x2d5c86a: mov    rdi,rbp
    0x2d5c86d: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2d5c872: mov    rdi,rbx
    0x2d5c875: mov    esi,eax
    0x2d5c877: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d5c87c: mov    rdi,r14
    0x2d5c87f: mov    rsi,QWORD PTR [rsp+0x8]
    0x2d5c884: mov    edx,r12d
    0x2d5c887: call   1e36b60 <GameCore::Map::IInstance::GetPlotXY(int) const@plt>
    0x2d5c88c: mov    rdi,r14
    0x2d5c88f: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d5c894: test   al,al
    0x2d5c896: je     2d5c820
    0x2d5c898: mov    rax,QWORD PTR [r15]
    0x2d5c89b: mov    esi,0x2
    0x2d5c8a0: mov    rdi,r15
    0x2d5c8a3: call   QWORD PTR [rax+0xe8]
    0x2d5c8a9: test   rax,rax
    0x2d5c8ac: je     2d5c820
    0x2d5c8b2: cmp    BYTE PTR [rax],0x0
    0x2d5c8b5: je     2d5c820
    0x2d5c8bb: mov    rdi,rax
    0x2d5c8be: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2d5c8c3: mov    ebx,eax
    0x2d5c8c5: mov    edi,ebx
    0x2d5c8c7: call   1e28220 <GameCore::Types::GetIndex(GameCore::DistrictTypes)@plt>
    0x2d5c8cc: mov    r12d,eax
    0x2d5c8cf: cmp    r12d,0xffffffff
    0x2d5c8d3: je     2d5c820
    0x2d5c8d9: cmp    ebx,0x8a32007d
    0x2d5c8df: je     2d5c820
    0x2d5c8e5: cmp    ebx,0x62f1b509
    0x2d5c8eb: je     2d5c820
    0x2d5c8f1: mov    rdi,rbp
    0x2d5c8f4: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x2d5c8f9: mov    ecx,0x64
    0x2d5c8fe: mov    rdi,rax
    0x2d5c901: mov    esi,r12d
    0x2d5c904: mov    rdx,r14
    0x2d5c907: call   1eb94f0 <GameCore::City::BuildQueue::CreateDistrict(GameCore::DistrictTypes, GameCore::PlotCoord const&, int)@plt>
    0x2d5c90c: jmp    2d5c820
    0x2d5c911: mov    rdi,r15
    0x2d5c914: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d5c919: mov    rdi,QWORD PTR [rsp+0x10]
    0x2d5c91e: mov    rax,QWORD PTR [rdi]
    0x2d5c921: lea    rsi,[rip+0x22cf01]        # 2f89829 <typeinfo name for std::__1::default_delete<GameCore::WorldBuilder::City::CommandCreate>+0x259>
    0x2d5c928: mov    edx,0xffffffff
    0x2d5c92d: call   QWORD PTR [rax+0x18]
    0x2d5c930: mov    r12,rax
    0x2d5c933: lea    r15,[rsp+0x28]
    0x2d5c938: lea    r14,[rsp+0x18]
    0x2d5c93d: mov    rax,QWORD PTR [r12]
    0x2d5c941: mov    rdi,r12
    0x2d5c944: call   QWORD PTR [rax+0x20]
    0x2d5c947: test   al,al
    0x2d5c949: je     2d5ca37
    0x2d5c94f: mov    rax,QWORD PTR [r12]
    0x2d5c953: xor    esi,esi
    0x2d5c955: mov    rdi,r12
    0x2d5c958: call   QWORD PTR [rax+0xf8]
    0x2d5c95e: mov    ebx,eax
    0x2d5c960: mov    rdi,r15
    0x2d5c963: mov    rsi,QWORD PTR [rsp+0x8]
    0x2d5c968: mov    edx,ebx
    0x2d5c96a: call   1e36b60 <GameCore::Map::IInstance::GetPlotXY(int) const@plt>
    0x2d5c96f: mov    rdi,r15
    0x2d5c972: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d5c977: test   al,al
    0x2d5c979: je     2d5c93d
    0x2d5c97b: mov    rax,QWORD PTR [r12]
    0x2d5c97f: mov    esi,0x1
    0x2d5c984: mov    rdi,r12
    0x2d5c987: call   QWORD PTR [rax+0xe8]
    0x2d5c98d: test   rax,rax
    0x2d5c990: je     2d5c93d
    0x2d5c992: cmp    BYTE PTR [rax],0x0
    0x2d5c995: je     2d5c93d
    0x2d5c997: mov    rdi,rax
    0x2d5c99a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2d5c99f: mov    edi,eax
    0x2d5c9a1: call   1fb6db0 <GameCore::Types::GetIndex(GameCore::BuildingTypes)@plt>
    0x2d5c9a6: mov    ebp,eax
    0x2d5c9a8: cmp    ebp,0xffffffff
    0x2d5c9ab: je     2d5c93d
    0x2d5c9ad: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d5c9b2: mov    rax,QWORD PTR [rdi]
    0x2d5c9b5: mov    esi,ebx
    0x2d5c9b7: call   QWORD PTR [rax+0x48]
    0x2d5c9ba: test   rax,rax
    0x2d5c9bd: je     2d5c93d
    0x2d5c9c3: mov    rcx,QWORD PTR [rax]
    0x2d5c9c6: mov    rdi,rax
    0x2d5c9c9: call   QWORD PTR [rcx+0x38]
    0x2d5c9cc: mov    rdi,r14
    0x2d5c9cf: mov    rsi,rax
    0x2d5c9d2: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2d5c9d7: mov    rdi,r14
    0x2d5c9da: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2d5c9df: test   al,al
    0x2d5c9e1: je     2d5c93d
    0x2d5c9e7: mov    rdi,r14
    0x2d5c9ea: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d5c9ef: mov    rdi,r13
    0x2d5c9f2: mov    esi,eax
    0x2d5c9f4: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2d5c9f9: test   al,al
    0x2d5c9fb: je     2d5c93d
    0x2d5ca01: mov    rdi,r14
    0x2d5ca04: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2d5ca09: test   rax,rax
    0x2d5ca0c: je     2d5c93d
    0x2d5ca12: mov    rdi,rax
    0x2d5ca15: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x2d5ca1a: mov    ecx,0x64
    0x2d5ca1f: xor    r8d,r8d
    0x2d5ca22: xor    r9d,r9d
    0x2d5ca25: mov    rdi,rax
    0x2d5ca28: mov    esi,ebp
    0x2d5ca2a: mov    rdx,r15
    0x2d5ca2d: call   1e6e710 <GameCore::City::BuildQueue::CreateBuilding(GameCore::BuildingTypes, GameCore::PlotCoord const&, int, bool, bool)@plt>
    0x2d5ca32: jmp    2d5c93d
    0x2d5ca37: mov    rdi,r12
    0x2d5ca3a: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d5ca3f: mov    rbx,QWORD PTR [rsp+0x10]
    0x2d5ca44: mov    rdi,rbx
    0x2d5ca47: call   1eb1ea0 <GameCore::WorldBuilder::City::ReadCityAttributes(Database::IDatabaseConnection1*)@plt>
    0x2d5ca4c: mov    rdi,rbx
    0x2d5ca4f: call   1eadfd0 <GameCore::WorldBuilder::City::ReadDistrictAttributes(Database::IDatabaseConnection1*)@plt>
    0x2d5ca54: call   2d5cae0 <GameCore::WorldBuilder::City::SetupOriginalCapitals()>
    0x2d5ca59: mov    rdi,rbx
    0x2d5ca5c: call   1f8ac80 <GameCore::WorldBuilder::Map::Serializer::ReadCityDependentAttributes(Database::IDatabaseConnection1*)@plt>
    0x2d5ca61: mov    al,0x1
    0x2d5ca63: add    rsp,0x48
    0x2d5ca67: pop    rbx
    0x2d5ca68: pop    r12
    0x2d5ca6a: pop    r13
    0x2d5ca6c: pop    r14
    0x2d5ca6e: pop    r15
    0x2d5ca70: pop    rbp
    0x2d5ca71: ret
    0x2d5ca72: jmp    2d5ca86
    0x2d5ca74: jmp    2d5ca86
    0x2d5ca76: jmp    2d5ca86
    0x2d5ca78: jmp    2d5ca86
    0x2d5ca7a: jmp    2d5caad
    0x2d5ca7c: jmp    2d5ca86
    0x2d5ca7e: jmp    2d5caad
    0x2d5ca80: jmp    2d5ca86
    0x2d5ca82: jmp    2d5ca86
    0x2d5ca84: jmp    2d5caad
    0x2d5ca86: mov    rbp,rax
    0x2d5ca89: mov    rdi,r12
    0x2d5ca8c: jmp    2d5cac3
    0x2d5ca8e: jmp    2d5caad
    0x2d5ca90: jmp    2d5caad
    0x2d5ca92: jmp    2d5ca98
    0x2d5ca94: jmp    2d5caad
    0x2d5ca96: jmp    2d5ca98
    0x2d5ca98: mov    rbp,rax
    0x2d5ca9b: lea    rdi,[rsp+0x28]
    0x2d5caa0: call   1eb3e30 <GameCore::City::InitializationParameters::~InitializationParameters()@plt>
    0x2d5caa5: jmp    2d5cac0
    0x2d5caa7: jmp    2d5cabd
    0x2d5caa9: jmp    2d5caad
    0x2d5caab: jmp    2d5cabd
    0x2d5caad: mov    rbp,rax
    0x2d5cab0: mov    rdi,r15
    0x2d5cab3: jmp    2d5cac3
    0x2d5cab5: jmp    2d5cabd
    0x2d5cab7: jmp    2d5cabd
    0x2d5cab9: jmp    2d5cabd
    0x2d5cabb: jmp    2d5cabd
    0x2d5cabd: mov    rbp,rax
    0x2d5cac0: mov    rdi,rbx
    0x2d5cac3: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d5cac8: mov    rdi,rbp
    0x2d5cacb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d5c6a0";
}
// XP2 pending 0x2d5cb70
bool GameCore::WorldBuilder::City::Serializer::GetRemappingList(GameCore::WorldBuilder::IDatabasePtr pkDatabase, GameCore::WorldBuilder::Player::Remapping::RemapList & kList) {
    /* XP2 assembly
    0x2d5cb70: mov    al,0x1
    0x2d5cb72: ret
    */
    throw "TODO: reconstruct 0x2d5cb70";
}
// XP2 pending 0x2d5bfa0
int GameCore::WorldBuilder::City::Serializer::CityIDToSerializedID(const GameCore::Player::CityID & kCityID) {
    /* XP2 assembly
    0x2d5bfa0: push   rbx
    0x2d5bfa1: mov    rbx,rdi
    0x2d5bfa4: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2d5bfa9: test   al,al
    0x2d5bfab: je     2d5bfcb
    0x2d5bfad: mov    rdi,rbx
    0x2d5bfb0: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2d5bfb5: test   rax,rax
    0x2d5bfb8: je     2d5bfcb
    0x2d5bfba: mov    rdi,rax
    0x2d5bfbd: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x2d5bfc2: mov    rdi,rax
    0x2d5bfc5: pop    rbx
    0x2d5bfc6: jmp    1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2d5bfcb: mov    eax,0xffffffff
    0x2d5bfd0: pop    rbx
    0x2d5bfd1: ret
    */
    throw "TODO: reconstruct 0x2d5bfa0";
}
// XP2 pending 0x2d5cb80
GameCore::Player::ComponentID GameCore::WorldBuilder::City::Serializer::SerializedIDToCityID(int id) {
    /* XP2 assembly
    0x2d5cb80: push   rbp
    0x2d5cb81: push   rbx
    0x2d5cb82: push   rax
    0x2d5cb83: mov    ebp,esi
    0x2d5cb85: mov    rbx,rdi
    0x2d5cb88: test   ebp,ebp
    0x2d5cb8a: js     2d5cbac
    0x2d5cb8c: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d5cb91: mov    rcx,QWORD PTR [rax]
    0x2d5cb94: mov    rdi,rax
    0x2d5cb97: call   QWORD PTR [rcx+0xd0]
    0x2d5cb9d: mov    rdi,rbx
    0x2d5cba0: mov    rsi,rax
    0x2d5cba3: mov    edx,ebp
    0x2d5cba5: call   1f4ccc0 <GameCore::Map::CityContainer::GetCity(unsigned int) const@plt>
    0x2d5cbaa: jmp    2d5cbb4
    0x2d5cbac: mov    rdi,rbx
    0x2d5cbaf: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2d5cbb4: mov    rax,rbx
    0x2d5cbb7: add    rsp,0x8
    0x2d5cbbb: pop    rbx
    0x2d5cbbc: pop    rbp
    0x2d5cbbd: ret
    */
    throw "TODO: reconstruct 0x2d5cb80";
}
// XP2 pending 0x2d5cad0
GameCore::City::Instance * GameCore::WorldBuilder::City::Serializer::SerializedIDToCityInstance(int id) {
    /* XP2 assembly
    0x2d5cad0: test   edi,edi
    0x2d5cad2: js     2d5cad9
    0x2d5cad4: jmp    1ea1250 <GameCore::City::CManager::EditCityAt(unsigned int)@plt>
    0x2d5cad9: xor    eax,eax
    0x2d5cadb: ret
    */
    throw "TODO: reconstruct 0x2d5cad0";
}
#endif // XP2 scaffold
