#include "xp2/GameCore/FreeCities/Instance.hpp"

namespace xp2::GameCore::FreeCities {

// XP2 pending 0x294bbc0
void Instance::InitializeSignals() {
    /* XP2 assembly
    0x294bbc0: ret
    */
    xp2::unimplemented(0x294bbc0);
}

// XP2 pending 0x294bc20
xp2::Type<"AutoVariableString"> Instance::toString() const {
    /* XP2 assembly
    0x294bc20: push   r14
    0x294bc22: push   rbx
    0x294bc23: push   rax
    0x294bc24: mov    r14,rsi
    0x294bc27: mov    rbx,rdi
    0x294bc2a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x294bc2f: mov    esi,0x100
    0x294bc34: mov    rdi,rbx
    0x294bc37: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x294bc3c: mov    edx,DWORD PTR [r14+0x8]
    0x294bc40: mov    ecx,DWORD PTR [r14+0x1c]
    0x294bc44: lea    rsi,[rip+0x5e946a]        # 2f350b5 <typeinfo name for GameCore::FreeCities::Instance::CreateUnits(char const*, GameCore::PlotCoord const&, int, int)::$_1+0x55>
    0x294bc4b: xor    eax,eax
    0x294bc4d: mov    rdi,rbx
    0x294bc50: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x294bc55: mov    rax,rbx
    0x294bc58: add    rsp,0x8
    0x294bc5c: pop    rbx
    0x294bc5d: pop    r14
    0x294bc5f: ret
    0x294bc60: mov    r14,rax
    0x294bc63: mov    rdi,rbx
    0x294bc66: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x294bc6b: mov    rdi,r14
    0x294bc6e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x294bc20);
}

// XP2 pending 0x294cbd0
bool Instance::StartRetaliationBehaviorTree(GameCore::PlayerTypes target) {
    /* XP2 assembly
    0x294cbd0: push   rbp
    0x294cbd1: push   r15
    0x294cbd3: push   r14
    0x294cbd5: push   r12
    0x294cbd7: push   rbx
    0x294cbd8: sub    rsp,0x20
    0x294cbdc: mov    r14d,esi
    0x294cbdf: mov    rbx,rdi
    0x294cbe2: cmp    DWORD PTR [rbx+0x24],0xffffffff
    0x294cbe6: jne    294cbee
    0x294cbe8: cmp    DWORD PTR [rbx+0x20],0xffffffff
    0x294cbec: je     294cbff
    0x294cbee: xor    ebp,ebp
    0x294cbf0: mov    eax,ebp
    0x294cbf2: add    rsp,0x20
    0x294cbf6: pop    rbx
    0x294cbf7: pop    r12
    0x294cbf9: pop    r14
    0x294cbfb: pop    r15
    0x294cbfd: pop    rbp
    0x294cbfe: ret
    0x294cbff: mov    rdi,rbx
    0x294cc02: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x294cc07: mov    rdi,rax
    0x294cc0a: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x294cc0f: mov    r15,rax
    0x294cc12: lea    rdi,[rip+0x5e8504]        # 2f3511d <typeinfo name for GameCore::FreeCities::Instance::CreateUnits(char const*, GameCore::PlotCoord const&, int, int)::$_1+0xbd>
    0x294cc19: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x294cc1e: mov    r12d,eax
    0x294cc21: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x294cc26: mov    rdi,rax
    0x294cc29: mov    esi,r14d
    0x294cc2c: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x294cc31: mov    rdi,rax
    0x294cc34: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x294cc39: mov    rbp,rax
    0x294cc3c: lea    rdi,[rsp+0x8]
    0x294cc41: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x294cc46: mov    rdi,rbp
    0x294cc49: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x294cc4e: test   eax,eax
    0x294cc50: je     294cc81
    0x294cc52: mov    rdi,rbp
    0x294cc55: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x294cc5a: mov    rdi,rax
    0x294cc5d: call   1f5b8a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::cbegin() const@plt>
    0x294cc62: mov    QWORD PTR [rsp+0x10],rax
    0x294cc67: lea    rdi,[rsp+0x10]
    0x294cc6c: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x294cc71: mov    rdi,rax
    0x294cc74: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x294cc79: mov    rax,QWORD PTR [rax]
    0x294cc7c: mov    QWORD PTR [rsp+0x8],rax
    0x294cc81: lea    rbp,[rsp+0x18]
    0x294cc86: lea    rsi,[rsp+0x8]
    0x294cc8b: mov    rdi,rbp
    0x294cc8e: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x294cc93: mov    ecx,0x1
    0x294cc98: mov    rdi,r15
    0x294cc9b: mov    esi,r12d
    0x294cc9e: mov    rdx,rbp
    0x294cca1: call   1f5b0d0 <GameCore::AI::Military::StartMilitaryOperation(unsigned int, GameCore::PlotCoord, bool)@plt>
    0x294cca6: mov    r15,rax
    0x294cca9: test   r15,r15
    0x294ccac: setne  bpl
    0x294ccb0: je     294cbf0
    0x294ccb6: lea    rdx,[rbx+0xc]
    0x294ccba: lea    rsi,[rsp+0x8]
    0x294ccbf: mov    rdi,r15
    0x294ccc2: call   1efebb0 <GameCore::AI::Operation::Operation::SetTargetAndRallyPoints(GameCore::PlotCoord const&, GameCore::PlotCoord const&)@plt>
    0x294ccc7: mov    rdi,rbx
    0x294ccca: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x294cccf: mov    rdi,rax
    0x294ccd2: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x294ccd7: mov    r12,rax
    0x294ccda: mov    rdi,r15
    0x294ccdd: call   1e654a0 <GameCore::AI::Operation::Operation::GetTreeManagerId() const@plt>
    0x294cce2: mov    rdi,r12
    0x294cce5: mov    esi,eax
    0x294cce7: call   1e00090 <GameCore::AI::BehaviorTree::Manager::FindById(unsigned int)@plt>
    0x294ccec: mov    r15,rax
    0x294ccef: test   r15,r15
    0x294ccf2: je     294cbf0
    0x294ccf8: mov    r12,rsp
    0x294ccfb: mov    rdi,r12
    0x294ccfe: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x294cd03: mov    edx,DWORD PTR [rbx+0x8]
    0x294cd06: lea    rsi,[rip+0x5e8421]        # 2f3512e <typeinfo name for GameCore::FreeCities::Instance::CreateUnits(char const*, GameCore::PlotCoord const&, int, int)::$_1+0xce>
    0x294cd0d: xor    eax,eax
    0x294cd0f: mov    rdi,r12
    0x294cd12: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x294cd17: mov    rsi,rsp
    0x294cd1a: mov    rdi,r15
    0x294cd1d: call   1eb44c0 <GameCore::AI::BehaviorTree::BehaviorTree::ChangeOwnerName(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x294cd22: mov    rdi,r15
    0x294cd25: call   1e6dd90 <GameCore::AI::BehaviorTree::BehaviorTree::GetTreeId() const@plt>
    0x294cd2a: mov    DWORD PTR [rbx+0x24],eax
    0x294cd2d: mov    DWORD PTR [rbx+0x20],r14d
    0x294cd31: mov    rdi,rsp
    0x294cd34: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x294cd39: jmp    294cbf0
    0x294cd3e: mov    rbx,rax
    0x294cd41: mov    rdi,rsp
    0x294cd44: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x294cd49: mov    rdi,rbx
    0x294cd4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x294cbd0);
}

// XP2 pending 0x29507b0
Instance::~Instance() {
    /* XP2 assembly
    0x29507b0: push   rbx
    0x29507b1: mov    rbx,rdi
    0x29507b4: lea    rdi,[rbx+0x48]
    0x29507b8: call   1f76770 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void>::~IndexList()@plt>
    0x29507bd: lea    rdi,[rbx+0x28]
    0x29507c1: call   1e6e060 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>::~IndexList()@plt>
    0x29507c6: mov    rdi,rbx
    0x29507c9: pop    rbx
    0x29507ca: jmp    1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    */
    xp2::unimplemented(0x29507b0);
}

// XP2 pending 0x2cb2630
const GameCore::PlotCoord & Instance::GetLocation() const {
    /* XP2 assembly
    0x2cb2630: lea    rax,[rdi+0xc]
    0x2cb2634: ret
    */
    xp2::unimplemented(0x2cb2630);
}

// XP2 pending 0x2cb2690
int Instance::GetIndex() const {
    /* XP2 assembly
    0x2cb2690: mov    eax,DWORD PTR [rdi+0x8]
    0x2cb2693: ret
    */
    xp2::unimplemented(0x2cb2690);
}

// XP2 pending 0x2cb26a0
int Instance::GetX() const {
    /* XP2 assembly
    0x2cb26a0: mov    eax,DWORD PTR [rdi+0xc]
    0x2cb26a3: ret
    */
    xp2::unimplemented(0x2cb26a0);
}

// XP2 pending 0x2cb26b0
int Instance::GetY() const {
    /* XP2 assembly
    0x2cb26b0: mov    eax,DWORD PTR [rdi+0x10]
    0x2cb26b3: ret
    */
    xp2::unimplemented(0x2cb26b0);
}

} // namespace xp2::GameCore::FreeCities
