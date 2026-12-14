#include "GameEffects/Objects/Game.hpp"

#include "GameEffects/ExternalTypes.hpp"

#include <bit>

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23eb610
Game::Game(Simulation::Modifiers::Events::Objects& objects, Simulation::Modifiers::Id subtype, Simulation::Modifiers::Id value)
    : ModifierObject(0), objects(objects), subtype(subtype), value(value) {}

// Linux XP2 RVA 0x23eb680
Simulation::Modifiers::ObjectTypeId Game::GetTypeId() const {
    return std::bit_cast<Simulation::Modifiers::ObjectTypeId>(std::array{0x443a48e2c7d95be2ULL, 0xedce29f9916d4987ULL});
}

// Linux XP2 RVA 0x23eb8b0
bool Game::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const Game*>(&other);
    return rhs && subtype == rhs->subtype && value == rhs->value;
}

// Linux XP2 RVA 0x23eb920
bool Game::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23eb950
Simulation::Modifiers::Events::Game* Game::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23eb970
const Simulation::Modifiers::Events::Game* Game::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23eb930
Simulation::Modifiers::Id Game::GetGameSubType() const { return subtype; }

// Linux XP2 RVA 0x23eb940
Simulation::Modifiers::Id Game::GetGameSubValue() const { return value; }

// Linux XP2 RVA 0x23eb740
Simulation::Modifiers::Events::ObjectInterface* Game::QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) {
    if (type == GameEffects::IGameInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::GameInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23eb6a0
Simulation::Modifiers::Object Game::GetPrimaryObject() { return Simulation::Modifiers::Events::MakeGameObject(objects, 0, 0); }

// XP2 pending 0x23eb660
void Game::Destruct() {
    /* XP2 assembly
    0x23eb660: push   rbx
    0x23eb661: mov    rbx,rdi
    0x23eb664: call   1e7cec0 <GameEffects::Objects::ModifierObject::~ModifierObject()@plt>
    0x23eb669: mov    rdi,rbx
    0x23eb66c: pop    rbx
    0x23eb66d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x23eb660);
}

// XP2 pending 0x23eb6c0
std::string Game::GetTypeName() const {
    /* XP2 assembly
    0x23eb6c0: push   r14
    0x23eb6c2: push   rbx
    0x23eb6c3: push   rax
    0x23eb6c4: mov    rbx,rdi
    0x23eb6c7: xorps  xmm0,xmm0
    0x23eb6ca: movups XMMWORD PTR [rbx],xmm0
    0x23eb6cd: mov    QWORD PTR [rbx+0x10],0x0
    0x23eb6d5: lea    r14,[rip+0xab9a19]        # 2ea50f5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf9c5>
    0x23eb6dc: mov    rdi,r14
    0x23eb6df: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23eb6e4: mov    rdi,rbx
    0x23eb6e7: mov    rsi,r14
    0x23eb6ea: mov    rdx,rax
    0x23eb6ed: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23eb6f2: mov    rax,rbx
    0x23eb6f5: add    rsp,0x8
    0x23eb6f9: pop    rbx
    0x23eb6fa: pop    r14
    0x23eb6fc: ret
    */
    ::xp2::unimplemented(0x23eb6c0);
}

// XP2 pending 0x23eb700
std::string Game::GetName() const {
    /* XP2 assembly
    0x23eb700: push   r14
    0x23eb702: push   rbx
    0x23eb703: push   rax
    0x23eb704: mov    rbx,rdi
    0x23eb707: xorps  xmm0,xmm0
    0x23eb70a: movups XMMWORD PTR [rbx],xmm0
    0x23eb70d: mov    QWORD PTR [rbx+0x10],0x0
    0x23eb715: lea    r14,[rip+0xb7e864]        # 2f69f80 <RecycledIDContainerVersion_Current+0x36c>
    0x23eb71c: mov    rdi,r14
    0x23eb71f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23eb724: mov    rdi,rbx
    0x23eb727: mov    rsi,r14
    0x23eb72a: mov    rdx,rax
    0x23eb72d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23eb732: mov    rax,rbx
    0x23eb735: add    rsp,0x8
    0x23eb739: pop    rbx
    0x23eb73a: pop    r14
    0x23eb73c: ret
    */
    ::xp2::unimplemented(0x23eb700);
}

// XP2 pending 0x23eb7d0
std::string Game::ToString() const {
    /* XP2 assembly
    0x23eb7d0: push   r14
    0x23eb7d2: push   rbx
    0x23eb7d3: push   rax
    0x23eb7d4: mov    rbx,rdi
    0x23eb7d7: xorps  xmm0,xmm0
    0x23eb7da: movups XMMWORD PTR [rbx],xmm0
    0x23eb7dd: mov    QWORD PTR [rbx+0x10],0x0
    0x23eb7e5: lea    r14,[rip+0xb7e794]        # 2f69f80 <RecycledIDContainerVersion_Current+0x36c>
    0x23eb7ec: mov    rdi,r14
    0x23eb7ef: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23eb7f4: mov    rdi,rbx
    0x23eb7f7: mov    rsi,r14
    0x23eb7fa: mov    rdx,rax
    0x23eb7fd: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23eb802: mov    rax,rbx
    0x23eb805: add    rsp,0x8
    0x23eb809: pop    rbx
    0x23eb80a: pop    r14
    0x23eb80c: ret
    */
    ::xp2::unimplemented(0x23eb7d0);
}

// XP2 pending 0x23eb810
bool Game::operator<(const GameEffects::IModifierObject & rhs) const {
    /* XP2 assembly
    0x23eb810: push   r15
    0x23eb812: push   r14
    0x23eb814: push   r12
    0x23eb816: push   rbx
    0x23eb817: push   rax
    0x23eb818: mov    rbx,rsi
    0x23eb81b: mov    r14,rdi
    0x23eb81e: movabs r15,0xedce29f9916d4987
    0x23eb828: movabs r12,0x443a48e2c7d95be2
    0x23eb832: mov    rax,QWORD PTR [rbx]
    0x23eb835: mov    rdi,rbx
    0x23eb838: call   QWORD PTR [rax+0x10]
    0x23eb83b: mov    rdi,rax
    0x23eb83e: mov    rsi,rdx
    0x23eb841: mov    rdx,r12
    0x23eb844: mov    rcx,r15
    0x23eb847: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23eb84c: test   al,al
    0x23eb84e: je     23eb86b
    0x23eb850: mov    ecx,DWORD PTR [r14+0x100]
    0x23eb857: mov    edx,DWORD PTR [rbx+0x100]
    0x23eb85d: mov    al,0x1
    0x23eb85f: cmp    ecx,edx
    0x23eb861: jl     23eb8a0
    0x23eb863: cmp    edx,ecx
    0x23eb865: jge    23eb890
    0x23eb867: xor    eax,eax
    0x23eb869: jmp    23eb8a0
    0x23eb86b: mov    rax,QWORD PTR [rbx]
    0x23eb86e: mov    rdi,rbx
    0x23eb871: call   QWORD PTR [rax+0x10]
    0x23eb874: mov    rdi,rax
    0x23eb877: mov    rsi,rdx
    0x23eb87a: mov    rdx,r12
    0x23eb87d: mov    rcx,r15
    0x23eb880: add    rsp,0x8
    0x23eb884: pop    rbx
    0x23eb885: pop    r12
    0x23eb887: pop    r14
    0x23eb889: pop    r15
    0x23eb88b: jmp    1f0cb20 <Types::operator<(Types::guid_t, Types::guid_t)@plt>
    0x23eb890: mov    eax,DWORD PTR [r14+0x104]
    0x23eb897: cmp    eax,DWORD PTR [rbx+0x104]
    0x23eb89d: setl   al
    0x23eb8a0: add    rsp,0x8
    0x23eb8a4: pop    rbx
    0x23eb8a5: pop    r12
    0x23eb8a7: pop    r14
    0x23eb8a9: pop    r15
    0x23eb8ab: ret
    */
    ::xp2::unimplemented(0x23eb810);
}

} // namespace GameEffects::Objects
