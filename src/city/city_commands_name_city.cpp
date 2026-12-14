
#if 0 // XP2 scaffold
// GameCore::City::Commands::NameCity
// XP2 pending 0x281c800
GameCore::City::Commands::NameCity::~NameCity() {
    /* XP2 assembly
    0x281c800: push   rbx
    0x281c801: mov    rbx,rdi
    0x281c804: call   1f764e0 <GameCore::City::Commands::BaseHandler::~BaseHandler()@plt>
    0x281c809: mov    rdi,rbx
    0x281c80c: pop    rbx
    0x281c80d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x281c800";
}
// XP2 pending 0x281c2f0
void GameCore::City::Commands::NameCity::Register() {
    /* XP2 assembly
    0x281c2f0: push   r14
    0x281c2f2: push   rbx
    0x281c2f3: push   rax
    0x281c2f4: call   1e3ccb0 <GameCore::City::Commands::Manager::Edit()@plt>
    0x281c2f9: mov    rbx,rax
    0x281c2fc: mov    rax,QWORD PTR [rbx]
    0x281c2ff: mov    r14,QWORD PTR [rax+0xb0]
    0x281c306: call   1f57a40 <GameCore::City::Commands::NameCity::Create()@plt>
    0x281c30b: mov    rdi,rbx
    0x281c30e: mov    rsi,rax
    0x281c311: mov    rax,r14
    0x281c314: add    rsp,0x8
    0x281c318: pop    rbx
    0x281c319: pop    r14
    0x281c31b: jmp    rax
    */
    throw "TODO: reconstruct 0x281c2f0";
}
// XP2 pending 0x281c320
GameCore::City::Commands::NameCity * GameCore::City::Commands::NameCity::Create() {
    /* XP2 assembly
    0x281c320: push   rbx
    0x281c321: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x281c326: lea    rdx,[rip+0x6fbaa5]        # 2f17dd2 <typeinfo name for GameCore::City::Commands::Manager+0x22>
    0x281c32d: mov    edi,0x10
    0x281c332: mov    ecx,0x15
    0x281c337: mov    r8d,0x33
    0x281c33d: xor    r9d,r9d
    0x281c340: mov    esi,eax
    0x281c342: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x281c347: mov    rbx,rax
    0x281c34a: mov    rdi,rbx
    0x281c34d: call   1ec0ba0 <GameCore::City::Commands::NameCity::NameCity()@plt>
    0x281c352: mov    rax,rbx
    0x281c355: pop    rbx
    0x281c356: ret
    */
    throw "TODO: reconstruct 0x281c320";
}
// XP2 pending 0x281c360
GameCore::City::Commands::NameCity::NameCity() {
    /* XP2 assembly
    0x281c360: push   rbx
    0x281c361: mov    rbx,rdi
    0x281c364: call   1e4d7a0 <GameCore::City::Commands::BaseHandler::BaseHandler()@plt>
    0x281c369: mov    rax,QWORD PTR [rip+0x12f84c0]        # 3b14830 <vtable for GameCore::City::Commands::NameCity+0x5ac80>
    0x281c370: add    rax,0x10
    0x281c374: mov    QWORD PTR [rbx],rax
    0x281c377: mov    DWORD PTR [rbx+0xc],0xd79111d4
    0x281c37e: pop    rbx
    0x281c37f: ret
    */
    throw "TODO: reconstruct 0x281c360";
}
// XP2 pending 0x281c490
bool GameCore::City::Commands::NameCity::CanStart(const GameCore::City::Instance * pkCity, const GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::City::Commands::ResultsType * pkResults) {
    /* XP2 assembly
    0x281c490: mov    al,0x1
    0x281c492: ret
    */
    throw "TODO: reconstruct 0x281c490";
}
// XP2 pending 0x281c4a0
void GameCore::City::Commands::NameCity::Start(GameCore::City::Instance * pkCity, GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest) {
    /* XP2 assembly
    0x281c4a0: push   rbp
    0x281c4a1: push   r15
    0x281c4a3: push   r14
    0x281c4a5: push   r13
    0x281c4a7: push   r12
    0x281c4a9: push   rbx
    0x281c4aa: sub    rsp,0x48
    0x281c4ae: mov    r15,rcx
    0x281c4b1: mov    r14,rdx
    0x281c4b4: mov    r12,rsi
    0x281c4b7: mov    rbp,rdi
    0x281c4ba: mov    rax,QWORD PTR [rbp+0x0]
    0x281c4be: mov    rsi,QWORD PTR [r15+0x8]
    0x281c4c2: call   QWORD PTR [rax+0x48]
    0x281c4c5: mov    rbx,rax
    0x281c4c8: test   rbx,rbx
    0x281c4cb: je     281c64c
    0x281c4d1: test   r12,r12
    0x281c4d4: je     281c63b
    0x281c4da: mov    QWORD PTR [rsp+0x10],rbp
    0x281c4df: mov    QWORD PTR [rsp+0x18],r14
    0x281c4e4: mov    QWORD PTR [rsp+0x20],r15
    0x281c4e9: add    rbx,0x10
    0x281c4ed: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x281c4f2: mov    rbp,rax
    0x281c4f5: mov    QWORD PTR [rsp+0x28],r12
    0x281c4fa: mov    rdi,r12
    0x281c4fd: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x281c502: mov    rdi,rbp
    0x281c505: mov    esi,eax
    0x281c507: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x281c50c: mov    rbp,rax
    0x281c50f: mov    rdi,rsp
    0x281c512: mov    QWORD PTR [rsp+0x30],rbx
    0x281c517: mov    rsi,rbx
    0x281c51a: call   1e8d9a0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1> const&)@plt>
    0x281c51f: lea    r15,[rsp+0x40]
    0x281c524: lea    r12,[rsp+0x38]
    0x281c529: xor    r13d,r13d
    0x281c52c: mov    rdi,rbp
    0x281c52f: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x281c534: mov    rbx,rax
    0x281c537: mov    rdi,rbx
    0x281c53a: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x281c53f: mov    QWORD PTR [rsp+0x40],rax
    0x281c544: mov    rdi,rbx
    0x281c547: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x281c54c: mov    QWORD PTR [rsp+0x8],rax
    0x281c551: mov    rdi,r15
    0x281c554: lea    rsi,[rsp+0x8]
    0x281c559: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x281c55e: mov    r14d,r13d
    0x281c561: test   al,al
    0x281c563: mov    rbx,rsp
    0x281c566: je     281c600
    0x281c56c: nop    DWORD PTR [rax+0x0]
    0x281c570: mov    rdi,r15
    0x281c573: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x281c578: mov    rcx,QWORD PTR [rax]
    0x281c57b: mov    rdi,rax
    0x281c57e: call   QWORD PTR [rcx+0x30]
    0x281c581: mov    rdi,r12
    0x281c584: mov    rsi,rax
    0x281c587: call   1ef59a0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT(char const*)@plt>
    0x281c58c: mov    rdi,rbx
    0x281c58f: mov    rsi,r12
    0x281c592: call   1e2b410 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::operator==(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1> const&) const@plt>
    0x281c597: test   al,al
    0x281c599: jne    281c5c1
    0x281c59b: mov    rdi,r12
    0x281c59e: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x281c5a3: mov    rdi,r15
    0x281c5a6: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x281c5ab: mov    rdi,r15
    0x281c5ae: lea    rsi,[rsp+0x8]
    0x281c5b3: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x281c5b8: test   al,al
    0x281c5ba: jne    281c570
    0x281c5bc: mov    r14d,r13d
    0x281c5bf: jmp    281c600
    0x281c5c1: mov    rdi,QWORD PTR [rsp+0x30]
    0x281c5c6: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x281c5cb: mov    rcx,rax
    0x281c5ce: lea    r14d,[r13+0x1]
    0x281c5d2: xor    eax,eax
    0x281c5d4: mov    rdi,rbx
    0x281c5d7: lea    rsi,[rip+0x6fb854]        # 2f17e32 <typeinfo name for GameCore::City::Commands::Manager+0x82>
    0x281c5de: mov    rdx,rcx
    0x281c5e1: mov    ecx,r14d
    0x281c5e4: call   1f569f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::Format(char const*, ...)@plt>
    0x281c5e9: mov    rdi,r12
    0x281c5ec: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x281c5f1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x281c600: cmp    r13d,r14d
    0x281c603: mov    r13d,r14d
    0x281c606: jne    281c52c
    0x281c60c: mov    rdi,rsp
    0x281c60f: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x281c614: mov    r12,QWORD PTR [rsp+0x28]
    0x281c619: mov    rdi,r12
    0x281c61c: mov    rsi,rax
    0x281c61f: call   1fb93f8 <GameCore::City::Instance::SetName(char const*)@plt>
    0x281c624: mov    rdi,rsp
    0x281c627: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x281c62c: mov    r15,QWORD PTR [rsp+0x20]
    0x281c631: mov    r14,QWORD PTR [rsp+0x18]
    0x281c636: mov    rbp,QWORD PTR [rsp+0x10]
    0x281c63b: mov    rdi,rbp
    0x281c63e: mov    rsi,r12
    0x281c641: mov    rdx,r14
    0x281c644: mov    rcx,r15
    0x281c647: call   1f25540 <GameCore::City::Commands::BaseHandler::Start(GameCore::City::Instance*, GameCore::District::Instance*, GameCore::City::Commands::Command const&)@plt>
    0x281c64c: add    rsp,0x48
    0x281c650: pop    rbx
    0x281c651: pop    r12
    0x281c653: pop    r13
    0x281c655: pop    r14
    0x281c657: pop    r15
    0x281c659: pop    rbp
    0x281c65a: ret
    0x281c65b: jmp    281c672
    0x281c65d: jmp    281c663
    0x281c65f: jmp    281c672
    0x281c661: jmp    281c672
    0x281c663: mov    rbx,rax
    0x281c666: lea    rdi,[rsp+0x38]
    0x281c66b: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x281c670: jmp    281c675
    0x281c672: mov    rbx,rax
    0x281c675: mov    rdi,rsp
    0x281c678: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x281c67d: mov    rdi,rbx
    0x281c680: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x281c4a0";
}
// XP2 pending 0x281c690
GameCore::SharedParameters::InstanceRef GameCore::City::Commands::NameCity::MakeParameters() const {
    /* XP2 assembly
    0x281c690: push   rbp
    0x281c691: push   r14
    0x281c693: push   rbx
    0x281c694: mov    rbx,rdi
    0x281c697: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x281c69c: mov    r14d,eax
    0x281c69f: lea    rdx,[rip+0x6fb72c]        # 2f17dd2 <typeinfo name for GameCore::City::Commands::Manager+0x22>
    0x281c6a6: mov    edi,0x18
    0x281c6ab: mov    ecx,0x80
    0x281c6b0: mov    r8d,0x33
    0x281c6b6: xor    r9d,r9d
    0x281c6b9: mov    esi,r14d
    0x281c6bc: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x281c6c1: mov    rbp,rax
    0x281c6c4: xorps  xmm0,xmm0
    0x281c6c7: movups XMMWORD PTR [rbp+0x0],xmm0
    0x281c6cb: mov    QWORD PTR [rbp+0x10],0x0
    0x281c6d3: mov    rdi,rbp
    0x281c6d6: call   1f6da80 <GameCore::City::Commands::NameCity::ClassParameters::ClassParameters()@plt>
    0x281c6db: xor    edx,edx
    0x281c6dd: mov    rdi,rbx
    0x281c6e0: mov    rsi,rbp
    0x281c6e3: call   1f7c190 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::shared_ptr<GameCore::City::Commands::NameCity::ClassParameters>(GameCore::City::Commands::NameCity::ClassParameters*, std::__1::enable_if<is_convertible<GameCore::City::Commands::NameCity::ClassParameters*, GameCore::SharedParameters::Instance*>::value, std::__1::shared_ptr<GameCore::SharedParameters::Instance>::__nat>::type)@plt>
    0x281c6e8: mov    rax,rbx
    0x281c6eb: pop    rbx
    0x281c6ec: pop    r14
    0x281c6ee: pop    rbp
    0x281c6ef: ret
    0x281c6f0: mov    rbx,rax
    0x281c6f3: lea    rdx,[rip+0x6fb6d8]        # 2f17dd2 <typeinfo name for GameCore::City::Commands::Manager+0x22>
    0x281c6fa: mov    ecx,0x80
    0x281c6ff: mov    r8d,0x33
    0x281c705: xor    r9d,r9d
    0x281c708: mov    rdi,rbp
    0x281c70b: mov    esi,r14d
    0x281c70e: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x281c713: mov    rdi,rbx
    0x281c716: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x281c690";
}
// XP2 pending 0x281c820
bool GameCore::City::Commands::NameCity::UpdatesEndTurnBlockingState() const {
    /* XP2 assembly
    0x281c820: mov    al,0x1
    0x281c822: ret
    */
    throw "TODO: reconstruct 0x281c820";
}
// XP2 pending 0x281c830
GameCore::City::Commands::NameCity::ClassParameters * GameCore::City::Commands::NameCity::EditParameters(GameCore::SharedParameters::Instance * pkParameters) const {
    /* XP2 assembly
    0x281c830: mov    rax,rsi
    0x281c833: ret
    */
    throw "TODO: reconstruct 0x281c830";
}
// XP2 pending 0x281c840
const GameCore::City::Commands::NameCity::ClassParameters * GameCore::City::Commands::NameCity::GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const {
    /* XP2 assembly
    0x281c840: mov    rax,rsi
    0x281c843: ret
    */
    throw "TODO: reconstruct 0x281c840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::NameCity::ClassParameters
// XP2 pending 0x281c750
GameCore::City::Commands::NameCity::ClassParameters::ClassParameters() {
    /* XP2 assembly
    0x281c750: push   r14
    0x281c752: push   rbx
    0x281c753: push   rax
    0x281c754: mov    rbx,rdi
    0x281c757: call   1f55ab0 <GameCore::SharedParameters::Instance::Instance()@plt>
    0x281c75c: mov    rax,QWORD PTR [rip+0x12ef50d]        # 3b0bc70 <vtable for GameCore::City::Commands::NameCity::ClassParameters+0x52038>
    0x281c763: add    rax,0x10
    0x281c767: mov    QWORD PTR [rbx],rax
    0x281c76a: lea    rdi,[rbx+0x10]
    0x281c76e: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x281c773: add    rsp,0x8
    0x281c777: pop    rbx
    0x281c778: pop    r14
    0x281c77a: ret
    0x281c77b: mov    r14,rax
    0x281c77e: mov    rdi,rbx
    0x281c781: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x281c786: mov    rdi,r14
    0x281c789: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x281c750";
}
// XP2 pending 0x281c850
GameCore::City::Commands::NameCity::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x281c850: push   rbx
    0x281c851: mov    rbx,rdi
    0x281c854: mov    rax,QWORD PTR [rip+0x12ef415]        # 3b0bc70 <vtable for GameCore::City::Commands::NameCity::ClassParameters+0x52038>
    0x281c85b: add    rax,0x10
    0x281c85f: mov    QWORD PTR [rbx],rax
    0x281c862: lea    rdi,[rbx+0x10]
    0x281c866: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x281c86b: mov    rdi,rbx
    0x281c86e: pop    rbx
    0x281c86f: jmp    1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    */
    throw "TODO: reconstruct 0x281c850";
}
// XP2 pending 0x281c880
GameCore::City::Commands::NameCity::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x281c880: push   rbx
    0x281c881: mov    rbx,rdi
    0x281c884: call   1ee6fe0 <GameCore::City::Commands::NameCity::ClassParameters::~ClassParameters()@plt>
    0x281c889: mov    rdi,rbx
    0x281c88c: pop    rbx
    0x281c88d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x281c880";
}
// XP2 pending 0x281c3c0
bool GameCore::City::Commands::NameCity::ClassParameters::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x281c3c0: push   r14
    0x281c3c2: push   rbx
    0x281c3c3: push   rax
    0x281c3c4: mov    rbx,rsi
    0x281c3c7: mov    r14,rdi
    0x281c3ca: lea    rsi,[rsp+0x4]
    0x281c3cf: mov    rdi,rbx
    0x281c3d2: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x281c3d7: lea    rsi,[r14+0x8]
    0x281c3db: mov    rdi,rbx
    0x281c3de: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x281c3e3: lea    rsi,[r14+0x10]
    0x281c3e7: mov    rdi,rbx
    0x281c3ea: call   1f79eb0 <Serialization::IStream& Serialization::operator>><Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>(Serialization::IStream&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&)@plt>
    0x281c3ef: mov    al,0x1
    0x281c3f1: add    rsp,0x8
    0x281c3f5: pop    rbx
    0x281c3f6: pop    r14
    0x281c3f8: ret
    */
    throw "TODO: reconstruct 0x281c3c0";
}
// XP2 pending 0x281c380
bool GameCore::City::Commands::NameCity::ClassParameters::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x281c380: push   r14
    0x281c382: push   rbx
    0x281c383: push   rax
    0x281c384: mov    rbx,rsi
    0x281c387: mov    r14,rdi
    0x281c38a: lea    rsi,[rip+0x6fbaaf]        # 2f17e40 <GameCore::City::Commands::CurrentVersion>
    0x281c391: mov    rdi,rbx
    0x281c394: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x281c399: lea    rsi,[r14+0x8]
    0x281c39d: mov    rdi,rbx
    0x281c3a0: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x281c3a5: lea    rsi,[r14+0x10]
    0x281c3a9: mov    rdi,rbx
    0x281c3ac: call   1ed3100 <Serialization::OStream& Serialization::operator<< <Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>(Serialization::OStream&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1> const&)@plt>
    0x281c3b1: mov    al,0x1
    0x281c3b3: add    rsp,0x8
    0x281c3b7: pop    rbx
    0x281c3b8: pop    r14
    0x281c3ba: ret
    */
    throw "TODO: reconstruct 0x281c380";
}
// XP2 pending 0x281c400
bool GameCore::City::Commands::NameCity::ClassParameters::Read(const Data::TypedVariantMap & kParameters) {
    /* XP2 assembly
    0x281c400: push   rbx
    0x281c401: mov    rax,rsi
    0x281c404: mov    rbx,rdi
    0x281c407: mov    rcx,QWORD PTR [rax]
    0x281c40a: mov    esi,0xd98081f5
    0x281c40f: mov    rdi,rax
    0x281c412: call   QWORD PTR [rcx+0x60]
    0x281c415: test   rax,rax
    0x281c418: je     281c431
    0x281c41a: mov    rdi,rax
    0x281c41d: call   1e75de0 <char const* Data::TypedVariant::GetAs<char const>() const@plt>
    0x281c422: add    rbx,0x10
    0x281c426: mov    rdi,rbx
    0x281c429: mov    rsi,rax
    0x281c42c: call   1ede330 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::operator=(char const*)@plt>
    0x281c431: mov    al,0x1
    0x281c433: pop    rbx
    0x281c434: ret
    */
    throw "TODO: reconstruct 0x281c400";
}
// XP2 pending 0x281c440
AutoVariableString GameCore::City::Commands::NameCity::ClassParameters::toString() const {
    /* XP2 assembly
    0x281c440: push   r14
    0x281c442: push   rbx
    0x281c443: push   rax
    0x281c444: mov    r14,rsi
    0x281c447: mov    rbx,rdi
    0x281c44a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x281c44f: mov    esi,0x80
    0x281c454: mov    rdi,rbx
    0x281c457: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x281c45c: mov    edx,DWORD PTR [r14+0x8]
    0x281c460: lea    rsi,[rip+0x778efe]        # 2f95365 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildImprovement::ClassParameters>+0xd5>
    0x281c467: xor    eax,eax
    0x281c469: mov    rdi,rbx
    0x281c46c: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x281c471: mov    rax,rbx
    0x281c474: add    rsp,0x8
    0x281c478: pop    rbx
    0x281c479: pop    r14
    0x281c47b: ret
    0x281c47c: mov    r14,rax
    0x281c47f: mov    rdi,rbx
    0x281c482: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x281c487: mov    rdi,r14
    0x281c48a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x281c440";
}
#endif // XP2 scaffold
