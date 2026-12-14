#include "xp2/GameCore/Unit/Espionage.hpp"

namespace xp2::GameCore::Unit {

// XP2 pending 0x2c15fe0
Espionage::~Espionage() {
    /* XP2 assembly
    0x2c15fe0: push   rbx
    0x2c15fe1: mov    rbx,rdi
    0x2c15fe4: lea    rdi,[rbx+0x28]
    0x2c15fe8: call   1e51c90 <eastl::vector<GameCore::Unit::EspionageTimeReduction, eastl::allocator>::~vector()@plt>
    0x2c15fed: lea    rdi,[rbx+0x8]
    0x2c15ff1: call   1eabe40 <eastl::vector<GameCore::Unit::EspionageBonus, eastl::allocator>::~vector()@plt>
    0x2c15ff6: mov    rdi,rbx
    0x2c15ff9: pop    rbx
    0x2c15ffa: jmp    1f88790 <GameCore::ParentPtr<GameCore::Unit::Instance>::~ParentPtr()@plt>
    */
    xp2::unimplemented(0x2c15fe0);
}

// XP2 pending 0x2c16490
xp2::Type<"Localization::String"> Espionage::GetLootName() const {
    /* XP2 assembly
    0x2c16490: push   r15
    0x2c16492: push   r14
    0x2c16494: push   r12
    0x2c16496: push   rbx
    0x2c16497: sub    rsp,0x88
    0x2c1649e: mov    rbx,rsi
    0x2c164a1: mov    r14,rdi
    0x2c164a4: call   1f25880 <GameCore::Definitions::GetGreatWorkDefinitions()@plt>
    0x2c164a9: mov    r15,rax
    0x2c164ac: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2c164b1: mov    r12,rax
    0x2c164b4: lea    rsi,[rip+0x35a8dd]        # 2f70d98 <Serialization::CurrentVersion+0x4>
    0x2c164bb: mov    rdi,r14
    0x2c164be: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c164c3: mov    rdi,rbx
    0x2c164c6: call   1fb6340 <GameCore::Unit::Espionage::GetSiphonedGold() const@plt>
    0x2c164cb: test   eax,eax
    0x2c164cd: jle    2c1650e
    0x2c164cf: lea    rsi,[rip+0x35a8d8]        # 2f70dae <Serialization::CurrentVersion+0x1a>
    0x2c164d6: lea    rdi,[rsp+0x8]
    0x2c164db: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c164e0: lea    rsi,[rsp+0x8]
    0x2c164e5: mov    rdi,r14
    0x2c164e8: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2c164ed: lea    rdi,[rsp+0x8]
    0x2c164f2: call   1e2f960 <Localization::String::~String()@plt>
    0x2c164f7: mov    rdi,rbx
    0x2c164fa: call   1fb6340 <GameCore::Unit::Espionage::GetSiphonedGold() const@plt>
    0x2c164ff: mov    rdi,r14
    0x2c16502: mov    esi,eax
    0x2c16504: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2c16509: jmp    2c165be
    0x2c1650e: mov    rdi,rbx
    0x2c16511: call   1f58a30 <GameCore::Unit::Espionage::GetStolenBoost() const@plt>
    0x2c16516: cmp    eax,0xffffffff
    0x2c16519: je     2c1656a
    0x2c1651b: lea    rsi,[rip+0x35a8b6]        # 2f70dd8 <Serialization::CurrentVersion+0x44>
    0x2c16522: lea    rdi,[rsp+0x8]
    0x2c16527: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c1652c: lea    rsi,[rsp+0x8]
    0x2c16531: mov    rdi,r14
    0x2c16534: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2c16539: lea    rdi,[rsp+0x8]
    0x2c1653e: call   1e2f960 <Localization::String::~String()@plt>
    0x2c16543: mov    rdi,rbx
    0x2c16546: call   1f58a30 <GameCore::Unit::Espionage::GetStolenBoost() const@plt>
    0x2c1654b: mov    rdi,r12
    0x2c1654e: mov    esi,eax
    0x2c16550: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x2c16555: mov    rdi,rax
    0x2c16558: call   1f8af50 <GameCore::Definition::Technology::GetName() const@plt>
    0x2c1655d: mov    rdi,r14
    0x2c16560: mov    rsi,rax
    0x2c16563: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c16568: jmp    2c165be
    0x2c1656a: mov    rdi,rbx
    0x2c1656d: call   1e0e9b0 <GameCore::Unit::Espionage::GetStolenGreatWork() const@plt>
    0x2c16572: cmp    eax,0xffffffff
    0x2c16575: je     2c165be
    0x2c16577: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x2c1657c: mov    rdi,rax
    0x2c1657f: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x2c16584: mov    r12,rax
    0x2c16587: mov    rdi,rbx
    0x2c1658a: call   1e0e9b0 <GameCore::Unit::Espionage::GetStolenGreatWork() const@plt>
    0x2c1658f: mov    rdi,r12
    0x2c16592: mov    esi,eax
    0x2c16594: call   1f3e2e0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2c16599: mov    rdi,rbx
    0x2c1659c: call   1e0e9b0 <GameCore::Unit::Espionage::GetStolenGreatWork() const@plt>
    0x2c165a1: mov    rdi,r15
    0x2c165a4: mov    esi,eax
    0x2c165a6: call   1edea40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::At(unsigned int) const@plt>
    0x2c165ab: mov    rdi,rax
    0x2c165ae: call   1e56e60 <GameCore::Definition::GreatWork::GetName() const@plt>
    0x2c165b3: mov    rdi,r14
    0x2c165b6: mov    rsi,rax
    0x2c165b9: call   1f507a0 <Localization::String::operator=(char const*)@plt>
    0x2c165be: mov    rax,r14
    0x2c165c1: add    rsp,0x88
    0x2c165c8: pop    rbx
    0x2c165c9: pop    r12
    0x2c165cb: pop    r14
    0x2c165cd: pop    r15
    0x2c165cf: ret
    0x2c165d0: jmp    2c165e9
    0x2c165d2: jmp    2c165d8
    0x2c165d4: jmp    2c165e9
    0x2c165d6: jmp    2c165e9
    0x2c165d8: mov    rbx,rax
    0x2c165db: lea    rdi,[rsp+0x8]
    0x2c165e0: call   1e2f960 <Localization::String::~String()@plt>
    0x2c165e5: jmp    2c165ec
    0x2c165e7: jmp    2c165e9
    0x2c165e9: mov    rbx,rax
    0x2c165ec: mov    rdi,r14
    0x2c165ef: call   1e2f960 <Localization::String::~String()@plt>
    0x2c165f4: mov    rdi,rbx
    0x2c165f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c16490);
}

// XP2 pending 0x2c16600
xp2::Type<"Localization::String"> Espionage::GetPursuingSpyName() const {
    /* XP2 assembly
    0x2c16600: push   r15
    0x2c16602: push   r14
    0x2c16604: push   rbx
    0x2c16605: sub    rsp,0x10
    0x2c16609: mov    rbx,rsi
    0x2c1660c: mov    r14,rdi
    0x2c1660f: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2c16614: mov    r15,rax
    0x2c16617: mov    rdi,rbx
    0x2c1661a: call   1e25ba0 <GameCore::ParentPtr<GameCore::Unit::Instance>::operator->() const@plt>
    0x2c1661f: mov    rdi,rax
    0x2c16622: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2c16627: lea    rbx,[rsp+0x8]
    0x2c1662c: mov    rdi,rbx
    0x2c1662f: mov    rsi,rax
    0x2c16632: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2c16637: mov    rdi,r15
    0x2c1663a: mov    rsi,rbx
    0x2c1663d: call   1e8dbc0 <GameCore::Rules::Espionage::Instance::GetCounterSpy(GameCore::PlotCoord)@plt>
    0x2c16642: test   rax,rax
    0x2c16645: je     2c16658
    0x2c16647: mov    rcx,QWORD PTR [rax]
    0x2c1664a: mov    rdi,rax
    0x2c1664d: call   QWORD PTR [rcx+0x30]
    0x2c16650: mov    rdi,r14
    0x2c16653: mov    rsi,rax
    0x2c16656: jmp    2c16662
    0x2c16658: lea    rsi,[rip+0x1e66f3]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c1665f: mov    rdi,r14
    0x2c16662: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2c16667: mov    rax,r14
    0x2c1666a: add    rsp,0x10
    0x2c1666e: pop    rbx
    0x2c1666f: pop    r14
    0x2c16671: pop    r15
    0x2c16673: ret
    */
    xp2::unimplemented(0x2c16600);
}

// XP2 pending 0x2c16680
xp2::Type<"AutoVariableString"> Espionage::toString() const {
    /* XP2 assembly
    0x2c16680: push   rbp
    0x2c16681: push   r15
    0x2c16683: push   r14
    0x2c16685: push   r13
    0x2c16687: push   r12
    0x2c16689: push   rbx
    0x2c1668a: sub    rsp,0x18
    0x2c1668e: mov    rbx,rsi
    0x2c16691: mov    r14,rdi
    0x2c16694: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c16699: mov    esi,0x200
    0x2c1669e: mov    rdi,r14
    0x2c166a1: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c166a6: mov    edx,DWORD PTR [rbx+0x48]
    0x2c166a9: mov    ecx,DWORD PTR [rbx+0x4c]
    0x2c166ac: mov    r8d,DWORD PTR [rbx+0x58]
    0x2c166b0: mov    r9d,DWORD PTR [rbx+0x5c]
    0x2c166b4: mov    eax,DWORD PTR [rbx+0x60]
    0x2c166b7: mov    QWORD PTR [rsp+0x10],rax
    0x2c166bc: mov    eax,DWORD PTR [rbx+0x64]
    0x2c166bf: mov    QWORD PTR [rsp+0x8],rax
    0x2c166c4: mov    eax,DWORD PTR [rbx+0x68]
    0x2c166c7: mov    QWORD PTR [rsp],rax
    0x2c166cb: movzx  r12d,BYTE PTR [rbx+0x80]
    0x2c166d3: mov    r13d,DWORD PTR [rbx+0x6c]
    0x2c166d7: mov    ebp,DWORD PTR [rbx+0x70]
    0x2c166da: movzx  r10d,BYTE PTR [rbx+0x81]
    0x2c166e2: mov    r11d,DWORD PTR [rbx+0x74]
    0x2c166e6: mov    r15d,DWORD PTR [rbx+0x78]
    0x2c166ea: mov    ebx,DWORD PTR [rbx+0x7c]
    0x2c166ed: lea    rsi,[rip+0x35a704]        # 2f70df8 <Serialization::CurrentVersion+0x64>
    0x2c166f4: mov    eax,0x0
    0x2c166f9: mov    rdi,r14
    0x2c166fc: push   rbx
    0x2c166fd: push   r15
    0x2c166ff: push   r11
    0x2c16701: push   r10
    0x2c16703: push   rbp
    0x2c16704: push   r13
    0x2c16706: push   r12
    0x2c16708: push   QWORD PTR [rsp+0x38]
    0x2c1670c: push   QWORD PTR [rsp+0x48]
    0x2c16710: push   QWORD PTR [rsp+0x58]
    0x2c16714: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c16719: add    rsp,0x50
    0x2c1671d: mov    rax,r14
    0x2c16720: add    rsp,0x18
    0x2c16724: pop    rbx
    0x2c16725: pop    r12
    0x2c16727: pop    r13
    0x2c16729: pop    r14
    0x2c1672b: pop    r15
    0x2c1672d: pop    rbp
    0x2c1672e: ret
    0x2c1672f: mov    rbx,rax
    0x2c16732: mov    rdi,r14
    0x2c16735: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c1673a: mov    rdi,rbx
    0x2c1673d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c16680);
}

// XP2 pending 0x2c2d440
GameCore::Unit::Espionage & Espionage::operator=(const GameCore::Unit::Espionage &) {
    /* XP2 assembly
    0x2c2d440: push   r14
    0x2c2d442: push   rbx
    0x2c2d443: push   rax
    0x2c2d444: mov    r14,rsi
    0x2c2d447: mov    rbx,rdi
    0x2c2d44a: call   1fb0b50 <GameCore::ParentPtr<GameCore::Unit::Instance>::operator=(GameCore::ParentPtr<GameCore::Unit::Instance> const&)@plt>
    0x2c2d44f: lea    rdi,[rbx+0x8]
    0x2c2d453: lea    rsi,[r14+0x8]
    0x2c2d457: call   1e10870 <eastl::vector<GameCore::Unit::EspionageBonus, eastl::allocator>::operator=(eastl::vector<GameCore::Unit::EspionageBonus, eastl::allocator> const&)@plt>
    0x2c2d45c: lea    rdi,[rbx+0x28]
    0x2c2d460: lea    rsi,[r14+0x28]
    0x2c2d464: call   1e0bbf0 <eastl::vector<GameCore::Unit::EspionageTimeReduction, eastl::allocator>::operator=(eastl::vector<GameCore::Unit::EspionageTimeReduction, eastl::allocator> const&)@plt>
    0x2c2d469: movups xmm0,XMMWORD PTR [r14+0x48]
    0x2c2d46e: movups xmm1,XMMWORD PTR [r14+0x58]
    0x2c2d473: movups xmm2,XMMWORD PTR [r14+0x68]
    0x2c2d478: movups xmm3,XMMWORD PTR [r14+0x72]
    0x2c2d47d: movups XMMWORD PTR [rbx+0x48],xmm0
    0x2c2d481: movups XMMWORD PTR [rbx+0x58],xmm1
    0x2c2d485: movups XMMWORD PTR [rbx+0x68],xmm2
    0x2c2d489: movups XMMWORD PTR [rbx+0x72],xmm3
    0x2c2d48d: mov    rax,rbx
    0x2c2d490: add    rsp,0x8
    0x2c2d494: pop    rbx
    0x2c2d495: pop    r14
    0x2c2d497: ret
    */
    xp2::unimplemented(0x2c2d440);
}

} // namespace xp2::GameCore::Unit
