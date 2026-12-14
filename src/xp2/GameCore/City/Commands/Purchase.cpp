#include "xp2/GameCore/City/Commands/Purchase.hpp"

namespace xp2::GameCore::City::Commands {

// XP2 pending 0x281c900
void Purchase::Register() {
    /* XP2 assembly
    0x281c900: push   r14
    0x281c902: push   rbx
    0x281c903: push   rax
    0x281c904: call   1e3ccb0 <GameCore::City::Commands::Manager::Edit()@plt>
    0x281c909: mov    rbx,rax
    0x281c90c: mov    rax,QWORD PTR [rbx]
    0x281c90f: mov    r14,QWORD PTR [rax+0xb0]
    0x281c916: call   1f71160 <GameCore::City::Commands::Purchase::Create()@plt>
    0x281c91b: mov    rdi,rbx
    0x281c91e: mov    rsi,rax
    0x281c921: mov    rax,r14
    0x281c924: add    rsp,0x8
    0x281c928: pop    rbx
    0x281c929: pop    r14
    0x281c92b: jmp    rax
    */
    xp2::unimplemented(0x281c900);
}

// XP2 pending 0x281c930
GameCore::City::Commands::Purchase * Purchase::Create() {
    /* XP2 assembly
    0x281c930: push   rbx
    0x281c931: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x281c936: lea    rdx,[rip+0x6fb673]        # 2f17fb0 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::NameCity::ClassParameters>+0x60>
    0x281c93d: mov    edi,0x10
    0x281c942: mov    ecx,0x27
    0x281c947: mov    r8d,0x33
    0x281c94d: xor    r9d,r9d
    0x281c950: mov    esi,eax
    0x281c952: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x281c957: mov    rbx,rax
    0x281c95a: mov    rdi,rbx
    0x281c95d: call   1e10340 <GameCore::City::Commands::Purchase::Purchase()@plt>
    0x281c962: mov    rax,rbx
    0x281c965: pop    rbx
    0x281c966: ret
    */
    xp2::unimplemented(0x281c930);
}

// XP2 pending 0x281c970
Purchase::Purchase() {
    /* XP2 assembly
    0x281c970: push   rbx
    0x281c971: mov    rbx,rdi
    0x281c974: call   1e4d7a0 <GameCore::City::Commands::BaseHandler::BaseHandler()@plt>
    0x281c979: mov    rax,QWORD PTR [rip+0x12f6a60]        # 3b133e0 <vtable for GameCore::City::Commands::Purchase+0x596f0>
    0x281c980: add    rax,0x10
    0x281c984: mov    QWORD PTR [rbx],rax
    0x281c987: mov    DWORD PTR [rbx+0xc],0x58dbb288
    0x281c98e: pop    rbx
    0x281c98f: ret
    */
    xp2::unimplemented(0x281c970);
}

// XP2 pending 0x281d580
GameCore::SharedParameters::InstanceRef Purchase::MakeParameters() const {
    /* XP2 assembly
    0x281d580: push   rbp
    0x281d581: push   r14
    0x281d583: push   rbx
    0x281d584: mov    rbx,rdi
    0x281d587: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x281d58c: mov    r14d,eax
    0x281d58f: lea    rdx,[rip+0x6faa1a]        # 2f17fb0 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::NameCity::ClassParameters>+0x60>
    0x281d596: mov    edi,0x28
    0x281d59b: mov    ecx,0x19b
    0x281d5a0: mov    r8d,0x33
    0x281d5a6: xor    r9d,r9d
    0x281d5a9: mov    esi,r14d
    0x281d5ac: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x281d5b1: mov    rbp,rax
    0x281d5b4: mov    rdi,rbp
    0x281d5b7: call   1e0fe30 <GameCore::City::Commands::Purchase::ClassParameters::ClassParameters()@plt>
    0x281d5bc: xor    edx,edx
    0x281d5be: mov    rdi,rbx
    0x281d5c1: mov    rsi,rbp
    0x281d5c4: call   1dfee40 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::shared_ptr<GameCore::City::Commands::Purchase::ClassParameters>(GameCore::City::Commands::Purchase::ClassParameters*, std::__1::enable_if<is_convertible<GameCore::City::Commands::Purchase::ClassParameters*, GameCore::SharedParameters::Instance*>::value, std::__1::shared_ptr<GameCore::SharedParameters::Instance>::__nat>::type)@plt>
    0x281d5c9: mov    rax,rbx
    0x281d5cc: pop    rbx
    0x281d5cd: pop    r14
    0x281d5cf: pop    rbp
    0x281d5d0: ret
    0x281d5d1: mov    rbx,rax
    0x281d5d4: lea    rdx,[rip+0x6fa9d5]        # 2f17fb0 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::NameCity::ClassParameters>+0x60>
    0x281d5db: mov    ecx,0x19b
    0x281d5e0: mov    r8d,0x33
    0x281d5e6: xor    r9d,r9d
    0x281d5e9: mov    rdi,rbp
    0x281d5ec: mov    esi,r14d
    0x281d5ef: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x281d5f4: mov    rdi,rbx
    0x281d5f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x281d580);
}

// XP2 pending 0x281d710
bool Purchase::MakeRequest(GameCore::BuildingTypes eBuildingType, GameCore::City::Commands::Request * pkRequest) {
    /* XP2 assembly
    0x281d710: push   rbp
    0x281d711: push   r15
    0x281d713: push   r14
    0x281d715: push   rbx
    0x281d716: sub    rsp,0x28
    0x281d71a: mov    rbx,rsi
    0x281d71d: mov    r14d,edi
    0x281d720: call   1f5aa90 <GameCore::City::Commands::Manager::Get()@plt>
    0x281d725: mov    rcx,QWORD PTR [rax]
    0x281d728: mov    esi,0x58dbb288
    0x281d72d: mov    rdi,rax
    0x281d730: call   QWORD PTR [rcx+0x78]
    0x281d733: mov    rbp,rax
    0x281d736: test   rbp,rbp
    0x281d739: je     281d7a6
    0x281d73b: mov    rdi,rbp
    0x281d73e: call   1e59aa0 <GameCore::City::Commands::BaseHandler::GetType() const@plt>
    0x281d743: mov    DWORD PTR [rbx],eax
    0x281d745: mov    rax,QWORD PTR [rbp+0x0]
    0x281d749: mov    r15,rsp
    0x281d74c: mov    rdi,r15
    0x281d74f: mov    rsi,rbp
    0x281d752: call   QWORD PTR [rax+0x30]
    0x281d755: mov    rax,QWORD PTR [rsp]
    0x281d759: mov    rcx,QWORD PTR [rsp+0x8]
    0x281d75e: xorps  xmm0,xmm0
    0x281d761: movaps XMMWORD PTR [rsp],xmm0
    0x281d765: mov    rdx,QWORD PTR [rbx+0x8]
    0x281d769: mov    QWORD PTR [rsp+0x18],rdx
    0x281d76e: mov    QWORD PTR [rbx+0x8],rax
    0x281d772: mov    rax,QWORD PTR [rbx+0x10]
    0x281d776: mov    QWORD PTR [rsp+0x20],rax
    0x281d77b: mov    QWORD PTR [rbx+0x10],rcx
    0x281d77f: lea    rdi,[rsp+0x18]
    0x281d784: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x281d789: mov    rdi,r15
    0x281d78c: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x281d791: mov    rax,QWORD PTR [rbp+0x0]
    0x281d795: mov    rdx,QWORD PTR [rbx+0x8]
    0x281d799: mov    rdi,rbp
    0x281d79c: mov    esi,r14d
    0x281d79f: call   QWORD PTR [rax+0x58]
    0x281d7a2: mov    al,0x1
    0x281d7a4: jmp    281d7a8
    0x281d7a6: xor    eax,eax
    0x281d7a8: add    rsp,0x28
    0x281d7ac: pop    rbx
    0x281d7ad: pop    r14
    0x281d7af: pop    r15
    0x281d7b1: pop    rbp
    0x281d7b2: ret
    */
    xp2::unimplemented(0x281d710);
}

// XP2 pending 0x281d880
bool Purchase::MakeRequest(GameCore::UnitTypes eUnitType, GameCore::MilitaryFormationTypes eMilitaryFormation, GameCore::City::Commands::Request * pkRequest) {
    /* XP2 assembly
    0x281d880: push   rbp
    0x281d881: push   r15
    0x281d883: push   r14
    0x281d885: push   r12
    0x281d887: push   rbx
    0x281d888: sub    rsp,0x20
    0x281d88c: mov    rbx,rdx
    0x281d88f: mov    r14d,esi
    0x281d892: mov    r15d,edi
    0x281d895: call   1f5aa90 <GameCore::City::Commands::Manager::Get()@plt>
    0x281d89a: mov    rcx,QWORD PTR [rax]
    0x281d89d: mov    esi,0x58dbb288
    0x281d8a2: mov    rdi,rax
    0x281d8a5: call   QWORD PTR [rcx+0x78]
    0x281d8a8: mov    rbp,rax
    0x281d8ab: test   rbp,rbp
    0x281d8ae: je     281d91e
    0x281d8b0: mov    rdi,rbp
    0x281d8b3: call   1e59aa0 <GameCore::City::Commands::BaseHandler::GetType() const@plt>
    0x281d8b8: mov    DWORD PTR [rbx],eax
    0x281d8ba: mov    rax,QWORD PTR [rbp+0x0]
    0x281d8be: mov    r12,rsp
    0x281d8c1: mov    rdi,r12
    0x281d8c4: mov    rsi,rbp
    0x281d8c7: call   QWORD PTR [rax+0x30]
    0x281d8ca: mov    rax,QWORD PTR [rsp]
    0x281d8ce: mov    rcx,QWORD PTR [rsp+0x8]
    0x281d8d3: xorps  xmm0,xmm0
    0x281d8d6: movaps XMMWORD PTR [rsp],xmm0
    0x281d8da: mov    rdx,QWORD PTR [rbx+0x8]
    0x281d8de: mov    QWORD PTR [rsp+0x10],rdx
    0x281d8e3: mov    QWORD PTR [rbx+0x8],rax
    0x281d8e7: mov    rax,QWORD PTR [rbx+0x10]
    0x281d8eb: mov    QWORD PTR [rsp+0x18],rax
    0x281d8f0: mov    QWORD PTR [rbx+0x10],rcx
    0x281d8f4: lea    rdi,[rsp+0x10]
    0x281d8f9: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x281d8fe: mov    rdi,r12
    0x281d901: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x281d906: mov    rax,QWORD PTR [rbp+0x0]
    0x281d90a: mov    rcx,QWORD PTR [rbx+0x8]
    0x281d90e: mov    rdi,rbp
    0x281d911: mov    esi,r15d
    0x281d914: mov    edx,r14d
    0x281d917: call   QWORD PTR [rax+0x68]
    0x281d91a: mov    al,0x1
    0x281d91c: jmp    281d920
    0x281d91e: xor    eax,eax
    0x281d920: add    rsp,0x20
    0x281d924: pop    rbx
    0x281d925: pop    r12
    0x281d927: pop    r14
    0x281d929: pop    r15
    0x281d92b: pop    rbp
    0x281d92c: ret
    */
    xp2::unimplemented(0x281d880);
}

// XP2 pending 0x281dc80
Purchase::~Purchase() {
    /* XP2 assembly
    0x281dc80: push   rbx
    0x281dc81: mov    rbx,rdi
    0x281dc84: call   1f764e0 <GameCore::City::Commands::BaseHandler::~BaseHandler()@plt>
    0x281dc89: mov    rdi,rbx
    0x281dc8c: pop    rbx
    0x281dc8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x281dc80);
}

// XP2 pending 0x281dca0
xp2::Type<"GameCore::City::Commands::Purchase::ClassParameters"> * Purchase::EditParameters(GameCore::SharedParameters::Instance * pkParameters) const {
    /* XP2 assembly
    0x281dca0: mov    rax,rsi
    0x281dca3: ret
    */
    xp2::unimplemented(0x281dca0);
}

// XP2 pending 0x281dcb0
const xp2::Type<"GameCore::City::Commands::Purchase::ClassParameters"> * Purchase::GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const {
    /* XP2 assembly
    0x281dcb0: mov    rax,rsi
    0x281dcb3: ret
    */
    xp2::unimplemented(0x281dcb0);
}

// XP2 pending 0x281c990
bool Purchase::ClassParameters::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x281c990: push   r14
    0x281c992: push   rbx
    0x281c993: push   rax
    0x281c994: mov    r14,rsi
    0x281c997: mov    rbx,rdi
    0x281c99a: lea    rsi,[rip+0x6fb80f]        # 2f181b0 <GameCore::City::Commands::CurrentVersion>
    0x281c9a1: mov    rdi,r14
    0x281c9a4: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x281c9a9: lea    rsi,[rbx+0x8]
    0x281c9ad: mov    rdi,r14
    0x281c9b0: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x281c9b5: lea    rsi,[rbx+0x14]
    0x281c9b9: mov    rdi,r14
    0x281c9bc: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x281c9c1: mov    eax,DWORD PTR [rbx+0x14]
    0x281c9c4: test   eax,eax
    0x281c9c6: je     281c9db
    0x281c9c8: cmp    eax,0x1
    0x281c9cb: jne    281c9f3
    0x281c9cd: lea    rsi,[rbx+0x18]
    0x281c9d1: mov    rdi,r14
    0x281c9d4: call   1f5e200 <void Serialization::EnumToStream<GameCore::BuildingTypes>(Serialization::OStream&, GameCore::BuildingTypes const&)@plt>
    0x281c9d9: jmp    281c9f3
    0x281c9db: lea    rsi,[rbx+0x18]
    0x281c9df: mov    rdi,r14
    0x281c9e2: call   1faa960 <void Serialization::EnumToStream<GameCore::UnitTypes>(Serialization::OStream&, GameCore::UnitTypes const&)@plt>
    0x281c9e7: lea    rsi,[rbx+0x1c]
    0x281c9eb: mov    rdi,r14
    0x281c9ee: call   1ee9e40 <void Serialization::EnumToStream<GameCore::MilitaryFormationTypes>(Serialization::OStream&, GameCore::MilitaryFormationTypes const&)@plt>
    0x281c9f3: lea    rsi,[rbx+0x20]
    0x281c9f7: mov    rdi,r14
    0x281c9fa: call   1f1b970 <void Serialization::EnumToStream<GameCore::YieldTypes>(Serialization::OStream&, GameCore::YieldTypes const&)@plt>
    0x281c9ff: add    rbx,0xc
    0x281ca03: mov    rdi,r14
    0x281ca06: mov    rsi,rbx
    0x281ca09: call   1f1db30 <Serialization::operator<<(Serialization::OStream&, GameCore::PlotCoord const&)@plt>
    0x281ca0e: mov    al,0x1
    0x281ca10: add    rsp,0x8
    0x281ca14: pop    rbx
    0x281ca15: pop    r14
    0x281ca17: ret
    */
    xp2::unimplemented(0x281c990);
}

// XP2 pending 0x281ca20
bool Purchase::ClassParameters::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x281ca20: push   r14
    0x281ca22: push   rbx
    0x281ca23: push   rax
    0x281ca24: mov    r14,rsi
    0x281ca27: mov    rbx,rdi
    0x281ca2a: lea    rsi,[rsp+0x4]
    0x281ca2f: mov    rdi,r14
    0x281ca32: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x281ca37: lea    rsi,[rbx+0x8]
    0x281ca3b: mov    rdi,r14
    0x281ca3e: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x281ca43: lea    rsi,[rbx+0x14]
    0x281ca47: mov    rdi,r14
    0x281ca4a: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x281ca4f: mov    eax,DWORD PTR [rbx+0x14]
    0x281ca52: test   eax,eax
    0x281ca54: je     281ca69
    0x281ca56: cmp    eax,0x1
    0x281ca59: jne    281ca81
    0x281ca5b: lea    rsi,[rbx+0x18]
    0x281ca5f: mov    rdi,r14
    0x281ca62: call   1fb08b0 <void Serialization::EnumFromStream<GameCore::BuildingTypes>(Serialization::IStream&, GameCore::BuildingTypes&)@plt>
    0x281ca67: jmp    281ca81
    0x281ca69: lea    rsi,[rbx+0x18]
    0x281ca6d: mov    rdi,r14
    0x281ca70: call   1ea73c0 <void Serialization::EnumFromStream<GameCore::UnitTypes>(Serialization::IStream&, GameCore::UnitTypes&)@plt>
    0x281ca75: lea    rsi,[rbx+0x1c]
    0x281ca79: mov    rdi,r14
    0x281ca7c: call   1f49dd0 <void Serialization::EnumFromStream<GameCore::MilitaryFormationTypes>(Serialization::IStream&, GameCore::MilitaryFormationTypes&)@plt>
    0x281ca81: lea    rsi,[rbx+0x20]
    0x281ca85: mov    rdi,r14
    0x281ca88: call   1f4efb0 <void Serialization::EnumFromStream<GameCore::YieldTypes>(Serialization::IStream&, GameCore::YieldTypes&)@plt>
    0x281ca8d: add    rbx,0xc
    0x281ca91: mov    rdi,r14
    0x281ca94: mov    rsi,rbx
    0x281ca97: call   1f8f620 <Serialization::operator>>(Serialization::IStream&, GameCore::PlotCoord&)@plt>
    0x281ca9c: mov    al,0x1
    0x281ca9e: add    rsp,0x8
    0x281caa2: pop    rbx
    0x281caa3: pop    r14
    0x281caa5: ret
    */
    xp2::unimplemented(0x281ca20);
}

// XP2 pending 0x281cab0
bool Purchase::ClassParameters::Read(const xp2::Type<"Data::TypedVariantMap"> & kParameters) {
    /* XP2 assembly
    0x281cab0: push   rbp
    0x281cab1: push   r14
    0x281cab3: push   rbx
    0x281cab4: mov    rbx,rsi
    0x281cab7: mov    r14,rdi
    0x281caba: mov    rax,QWORD PTR [rbx]
    0x281cabd: mov    esi,0xb5361112
    0x281cac2: mov    rdi,rbx
    0x281cac5: call   QWORD PTR [rax+0x60]
    0x281cac8: test   rax,rax
    0x281cacb: je     281cb01
    0x281cacd: mov    rdi,rax
    0x281cad0: call   1e600b0 <Data::TypedVariant::GetValue() const@plt>
    0x281cad5: mov    ebp,DWORD PTR [rax]
    0x281cad7: mov    DWORD PTR [r14+0x14],0x1
    0x281cadf: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x281cae4: mov    rdi,rax
    0x281cae7: mov    esi,ebp
    0x281cae9: call   1e728a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::Find(unsigned int) const@plt>
    0x281caee: test   rax,rax
    0x281caf1: je     281cb48
    0x281caf3: mov    rdi,rax
    0x281caf6: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x281cafb: mov    DWORD PTR [r14+0x18],eax
    0x281caff: jmp    281cb6a
    0x281cb01: mov    rax,QWORD PTR [rbx]
    0x281cb04: mov    esi,0x8ec26d13
    0x281cb09: mov    rdi,rbx
    0x281cb0c: call   QWORD PTR [rax+0x60]
    0x281cb0f: test   rax,rax
    0x281cb12: je     281cb4f
    0x281cb14: mov    rdi,rax
    0x281cb17: call   1e600b0 <Data::TypedVariant::GetValue() const@plt>
    0x281cb1c: mov    ebp,DWORD PTR [rax]
    0x281cb1e: mov    DWORD PTR [r14+0x14],0x0
    0x281cb26: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x281cb2b: mov    rdi,rax
    0x281cb2e: mov    esi,ebp
    0x281cb30: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x281cb35: test   rax,rax
    0x281cb38: je     281cb48
    0x281cb3a: mov    rdi,rax
    0x281cb3d: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x281cb42: mov    DWORD PTR [r14+0x18],eax
    0x281cb46: jmp    281cb6a
    0x281cb48: xor    eax,eax
    0x281cb4a: pop    rbx
    0x281cb4b: pop    r14
    0x281cb4d: pop    rbp
    0x281cb4e: ret
    0x281cb4f: mov    rax,QWORD PTR [rbx]
    0x281cb52: mov    esi,0xd17440ae
    0x281cb57: mov    rdi,rbx
    0x281cb5a: call   QWORD PTR [rax+0x60]
    0x281cb5d: test   rax,rax
    0x281cb60: je     281cb6a
    0x281cb62: mov    DWORD PTR [r14+0x14],0x4
    0x281cb6a: mov    rax,QWORD PTR [rbx]
    0x281cb6d: mov    esi,0x2b8aba02
    0x281cb72: mov    rdi,rbx
    0x281cb75: call   QWORD PTR [rax+0x60]
    0x281cb78: test   rax,rax
    0x281cb7b: je     281cb8b
    0x281cb7d: mov    rdi,rax
    0x281cb80: call   1e600b0 <Data::TypedVariant::GetValue() const@plt>
    0x281cb85: mov    eax,DWORD PTR [rax]
    0x281cb87: mov    DWORD PTR [r14+0x20],eax
    0x281cb8b: mov    rax,QWORD PTR [rbx]
    0x281cb8e: mov    esi,0x7ec3eadf
    0x281cb93: mov    rdi,rbx
    0x281cb96: call   QWORD PTR [rax+0x60]
    0x281cb99: test   rax,rax
    0x281cb9c: je     281cbac
    0x281cb9e: mov    rdi,rax
    0x281cba1: call   1e600b0 <Data::TypedVariant::GetValue() const@plt>
    0x281cba6: mov    eax,DWORD PTR [rax]
    0x281cba8: mov    DWORD PTR [r14+0x1c],eax
    0x281cbac: add    r14,0xc
    0x281cbb0: mov    esi,0x53777b05
    0x281cbb5: mov    edx,0x4a6c4a44
    0x281cbba: mov    rdi,rbx
    0x281cbbd: mov    rcx,r14
    0x281cbc0: pop    rbx
    0x281cbc1: pop    r14
    0x281cbc3: pop    rbp
    0x281cbc4: jmp    1e9e9f0 <GameCore::SharedParameters::SingleLocation::Read(Data::TypedVariantMap const&, unsigned int, unsigned int, GameCore::PlotCoord*)@plt>
    */
    xp2::unimplemented(0x281cab0);
}

// XP2 pending 0x281cbd0
xp2::Type<"AutoVariableString"> Purchase::ClassParameters::toString() const {
    /* XP2 assembly
    0x281cbd0: push   rbp
    0x281cbd1: push   r15
    0x281cbd3: push   r14
    0x281cbd5: push   rbx
    0x281cbd6: push   rax
    0x281cbd7: mov    rbx,rsi
    0x281cbda: mov    r14,rdi
    0x281cbdd: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x281cbe2: mov    esi,0x80
    0x281cbe7: mov    rdi,r14
    0x281cbea: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x281cbef: mov    ecx,DWORD PTR [rbx+0x14]
    0x281cbf2: test   ecx,ecx
    0x281cbf4: je     281cc3e
    0x281cbf6: cmp    ecx,0x1
    0x281cbf9: jne    281cc84
    0x281cbff: mov    r15d,DWORD PTR [rbx+0x8]
    0x281cc03: mov    edi,DWORD PTR [rbx+0x18]
    0x281cc06: call   1f57cb0 <GameCore::Types::GetName(GameCore::BuildingTypes)@plt>
    0x281cc0b: mov    rcx,rax
    0x281cc0e: mov    r8d,DWORD PTR [rbx+0x18]
    0x281cc12: mov    r9d,DWORD PTR [rbx+0x20]
    0x281cc16: mov    ebp,DWORD PTR [rbx+0xc]
    0x281cc19: mov    ebx,DWORD PTR [rbx+0x10]
    0x281cc1c: lea    rsi,[rip+0x6fb3ed]        # 2f18010 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::NameCity::ClassParameters>+0xc0>
    0x281cc23: mov    eax,0x0
    0x281cc28: mov    rdi,r14
    0x281cc2b: mov    edx,r15d
    0x281cc2e: push   rbx
    0x281cc2f: push   rbp
    0x281cc30: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x281cc35: add    rsp,0x10
    0x281cc39: jmp    281ccdc
    0x281cc3e: mov    r15d,DWORD PTR [rbx+0x8]
    0x281cc42: mov    edi,DWORD PTR [rbx+0x18]
    0x281cc45: call   1e96810 <GameCore::Types::GetName(GameCore::UnitTypes)@plt>
    0x281cc4a: mov    rcx,rax
    0x281cc4d: mov    r8d,DWORD PTR [rbx+0x18]
    0x281cc51: mov    r9d,DWORD PTR [rbx+0x1c]
    0x281cc55: mov    r10d,DWORD PTR [rbx+0x20]
    0x281cc59: mov    ebp,DWORD PTR [rbx+0xc]
    0x281cc5c: mov    ebx,DWORD PTR [rbx+0x10]
    0x281cc5f: sub    rsp,0x8
    0x281cc63: lea    rsi,[rip+0x6fb409]        # 2f18073 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::NameCity::ClassParameters>+0x123>
    0x281cc6a: mov    eax,0x0
    0x281cc6f: mov    rdi,r14
    0x281cc72: mov    edx,r15d
    0x281cc75: push   rbx
    0x281cc76: push   rbp
    0x281cc77: push   r10
    0x281cc79: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x281cc7e: add    rsp,0x20
    0x281cc82: jmp    281ccdc
    0x281cc84: mov    edx,DWORD PTR [rbx+0x8]
    0x281cc87: cmp    ecx,0x4
    0x281cc8a: jne    281ccaa
    0x281cc8c: mov    ecx,DWORD PTR [rbx+0x20]
    0x281cc8f: mov    r8d,DWORD PTR [rbx+0xc]
    0x281cc93: mov    r9d,DWORD PTR [rbx+0x10]
    0x281cc97: lea    rsi,[rip+0x6fb44c]        # 2f180ea <typeinfo name for std::__1::default_delete<GameCore::City::Commands::NameCity::ClassParameters>+0x19a>
    0x281cc9e: xor    eax,eax
    0x281cca0: mov    rdi,r14
    0x281cca3: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x281cca8: jmp    281ccdc
    0x281ccaa: mov    r8d,DWORD PTR [rbx+0x18]
    0x281ccae: mov    r9d,DWORD PTR [rbx+0x1c]
    0x281ccb2: mov    r10d,DWORD PTR [rbx+0x20]
    0x281ccb6: mov    ebp,DWORD PTR [rbx+0xc]
    0x281ccb9: mov    ebx,DWORD PTR [rbx+0x10]
    0x281ccbc: sub    rsp,0x8
    0x281ccc0: lea    rsi,[rip+0x6fb46d]        # 2f18134 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::NameCity::ClassParameters>+0x1e4>
    0x281ccc7: mov    eax,0x0
    0x281cccc: mov    rdi,r14
    0x281cccf: push   rbx
    0x281ccd0: push   rbp
    0x281ccd1: push   r10
    0x281ccd3: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x281ccd8: add    rsp,0x20
    0x281ccdc: mov    rax,r14
    0x281ccdf: add    rsp,0x8
    0x281cce3: pop    rbx
    0x281cce4: pop    r14
    0x281cce6: pop    r15
    0x281cce8: pop    rbp
    0x281cce9: ret
    0x281ccea: mov    rbx,rax
    0x281cced: mov    rdi,r14
    0x281ccf0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x281ccf5: mov    rdi,rbx
    0x281ccf8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x281cbd0);
}

// XP2 pending 0x281dc60
Purchase::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x281dc60: push   rbx
    0x281dc61: mov    rbx,rdi
    0x281dc64: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x281dc69: mov    rdi,rbx
    0x281dc6c: pop    rbx
    0x281dc6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x281dc60);
}

} // namespace xp2::GameCore::City::Commands
