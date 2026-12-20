#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameEffects/DefaultMakeObject.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/Objects/ArtifactExtraction.hpp"

#include <bit>

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23723d0
ArtifactExtraction::ArtifactExtraction(Simulation::Modifiers::Events::Objects& objects, Simulation::PlotCoord location, Simulation::Modifiers::Id turn)
    : ModifierObject(0), objects(objects), location(location), turn(turn),
      roll(objects.world.grants.game.GetRandNum(100)) {}

// Linux XP2 RVA 0x23724c0
Simulation::Modifiers::ObjectTypeId ArtifactExtraction::GetTypeId() const {
    return std::bit_cast<Simulation::Modifiers::ObjectTypeId>(std::array{0x4be91ded3cdd3a5cULL, 0xbb221a995c3eb5bfULL});
}

// Linux XP2 RVA 0x2372560
Simulation::Modifiers::Events::ObjectInterface* ArtifactExtraction::QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) {
    if (type == GameEffects::IPlotInterface::GetInterfaceTypeId()) return static_cast<GameEffects::IPlotInterface*>(this);
    if (type == GameEffects::IGameInterface::GetInterfaceTypeId()) return static_cast<GameEffects::IGameInterface*>(this);
    if (type == GameEffects::IRandomInterface::GetInterfaceTypeId()) return static_cast<GameEffects::IRandomInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23728e0
bool ArtifactExtraction::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23727b0
bool ArtifactExtraction::operator<(const GameEffects::IModifierObject& other) const {
    if (other.GetTypeId() != GetTypeId()) return other.GetTypeId() < GetTypeId();
    const auto& rhs = static_cast<const ArtifactExtraction&>(other);
    if (turn != rhs.turn) return turn < rhs.turn;
    // XP2 compares the addresses from the implicit coordinate pointer conversion.
    return std::less<const Simulation::Modifiers::Id*>{}(&location.x, &rhs.location.x);
}

// Linux XP2 RVA 0x2372860
bool ArtifactExtraction::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const ArtifactExtraction*>(&other);
    return rhs && turn == rhs->turn && location == rhs->location;
}

// Linux XP2 RVA 0x23728f0
GameCore::Game::Instance* ArtifactExtraction::EditGame() { return GameCore::Context::Globals::EditGame(); }

Simulation::Initialization::Initializer* ArtifactExtraction::GetInitializer() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x2372910
const GameCore::Game::Instance* ArtifactExtraction::GetGame() const { return GameCore::Context::Globals::GetGame(); }

// Linux XP2 RVA 0x2372930
GameEffects::PlotReference ArtifactExtraction::GetPlot() const {
    return Simulation::Modifiers::Events::BorrowPlot(GetInitializer(), GeometryPlot());
}

const GameCore::Map::IInstance::Plot* ArtifactExtraction::GeometryPlot() const {
    return objects.plots.map.GetPlot(location);
}

// Linux XP2 RVA 0x2372960
Simulation::Modifiers::Id ArtifactExtraction::GetPlotIndex() const {
    const auto* plot = GeometryPlot();
    return plot ? plot->GetIndex(objects.plots.map) : -1;
}

// Linux XP2 RVA 0x2372990
Simulation::PlotCoord ArtifactExtraction::GetPlotLocation() const { return location; }

// Linux XP2 RVA 0x23729d0
bool ArtifactExtraction::IsFixedLocation() const { return true; }

// Linux XP2 RVA 0x23729f0
Simulation::Modifiers::Id ArtifactExtraction::GetRandomValue(Simulation::Modifiers::Id index) const {
    return index == 0 ? roll : 100;
}

} // namespace GameEffects::Objects

namespace Simulation::Modifiers::Events {

// Linux XP2 RVA 0x2372b60
Object MakeObject(Objects& objects, PlotCoord location, Id turn) {
    return ObjectScope(objects).Make<GameEffects::Objects::ArtifactExtraction>(location, turn);
}

} // namespace Simulation::Modifiers::Events

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23724e0
std::string ArtifactExtraction::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_ARTIFACT_EXTRACTION";
}

// Linux XP2 RVA 0x2372520
std::string ArtifactExtraction::GetName() const {
    return "Artifact Extraction";
}

// XP2 pending 0x2372650
std::string ArtifactExtraction::ToString() const {
    /* XP2 assembly
    0x2372650: push   r15
    0x2372652: push   r14
    0x2372654: push   r13
    0x2372656: push   r12
    0x2372658: push   rbx
    0x2372659: sub    rsp,0x130
    0x2372660: mov    r12,rdi
    0x2372663: lea    r15,[rsp+0x98]
    0x237266b: mov    rbx,QWORD PTR [rip+0x17aac46]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x2372672: lea    r13,[rbx+0x40]
    0x2372676: mov    QWORD PTR [rsp+0x28],r13
    0x237267b: lea    r14,[rsp+0x30]
    0x2372680: mov    rax,QWORD PTR [rip+0x17a5bc1]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x2372687: lea    rcx,[rax+0x18]
    0x237268b: mov    QWORD PTR [rsp+0x18],rcx
    0x2372690: add    rax,0x40
    0x2372694: mov    QWORD PTR [rsp+0x98],rax
    0x237269c: mov    QWORD PTR [rsp+0x20],0x0
    0x23726a5: mov    rdi,r15
    0x23726a8: mov    rsi,r14
    0x23726ab: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23726b0: mov    QWORD PTR [rsp+0x120],0x0
    0x23726bc: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23726c1: mov    DWORD PTR [rsp+0x128],eax
    0x23726c8: lea    rax,[rbx+0x18]
    0x23726cc: mov    QWORD PTR [rsp+0x18],rax
    0x23726d1: add    rbx,0x68
    0x23726d5: mov    QWORD PTR [rsp+0x98],rbx
    0x23726dd: mov    QWORD PTR [rsp+0x28],r13
    0x23726e2: mov    rdi,r14
    0x23726e5: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x23726ea: mov    rax,QWORD PTR [rip+0x179a5e7]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x23726f1: add    rax,0x10
    0x23726f5: mov    QWORD PTR [rsp+0x30],rax
    0x23726fa: xorps  xmm0,xmm0
    0x23726fd: movups XMMWORD PTR [rsp+0x80],xmm0
    0x2372705: movups XMMWORD PTR [rsp+0x70],xmm0
    0x237270a: mov    DWORD PTR [rsp+0x90],0x18
    0x2372715: mov    rdi,rsp
    0x2372718: call   1f0dc20 <GameEffects::Objects::ArtifactExtraction::GetName() const@plt>
    0x237271d: lea    rdi,[rsp+0x28]
    0x2372722: mov    rsi,rsp
    0x2372725: call   1f2c200 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <char, std::__1::char_traits<char>, std::__1::allocator<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x237272a: mov    rdi,rsp
    0x237272d: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2372732: mov    rdi,r12
    0x2372735: mov    rsi,r14
    0x2372738: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x237273d: lea    rdi,[rsp+0x18]
    0x2372742: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x2372747: mov    rax,r12
    0x237274a: add    rsp,0x130
    0x2372751: pop    rbx
    0x2372752: pop    r12
    0x2372754: pop    r13
    0x2372756: pop    r14
    0x2372758: pop    r15
    0x237275a: ret
    0x237275b: jmp    237276a
    0x237275d: mov    rbx,rax
    0x2372760: mov    rdi,rsp
    0x2372763: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2372768: jmp    237276d
    0x237276a: mov    rbx,rax
    0x237276d: lea    rdi,[rsp+0x18]
    0x2372772: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x2372777: mov    rdi,rbx
    0x237277a: call   1f76d40 <_Unwind_Resume@plt>
    0x237277f: mov    rbx,rax
    0x2372782: mov    rsi,QWORD PTR [rip+0x179c8af]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x2372789: add    rsi,0x8
    0x237278d: lea    rdi,[rsp+0x18]
    0x2372792: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x2372797: jmp    237279c
    0x2372799: mov    rbx,rax
    0x237279c: mov    rdi,r15
    0x237279f: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23727a4: mov    rdi,rbx
    0x23727a7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2372650);
}

} // namespace GameEffects::Objects
