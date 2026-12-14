#include "xp2/GameCore/Player/Operations/RansomClan.hpp"

namespace xp2::GameCore::Player::Operations {

// XP2 pending 0x26a6950
xp2::Type<"Localization::String"> RansomClan::GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const {
    /* XP2 assembly
    0x26a6950: push   rbp
    0x26a6951: push   r15
    0x26a6953: push   r14
    0x26a6955: push   r13
    0x26a6957: push   r12
    0x26a6959: push   rbx
    0x26a695a: push   rax
    0x26a695b: mov    r12,rdx
    0x26a695e: mov    rbx,rsi
    0x26a6961: mov    r14,rdi
    0x26a6964: lea    rsi,[rip+0x85c890]        # 2f031fb <typeinfo name for GameCore::Player::Operations::InciteClan+0x2b>
    0x26a696b: call   1f58800 <Localization::String::String(char const*)@plt>
    0x26a6970: mov    esi,DWORD PTR [rbx+0xc]
    0x26a6973: mov    rdi,r12
    0x26a6976: call   1f6e9e0 <GameCore::Barbarian::Instance::FindFirstRansomUnit(GameCore::PlayerTypes) const@plt>
    0x26a697b: mov    r15,rax
    0x26a697e: test   r15,r15
    0x26a6981: je     26a69f1
    0x26a6983: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x26a6988: mov    rdi,rax
    0x26a698b: call   1e32b20 <GameCore::Barbarian::Manager::GetClansManager() const@plt>
    0x26a6990: mov    r13,rax
    0x26a6993: mov    rdi,r12
    0x26a6996: call   1e8b820 <GameCore::Barbarian::Instance::GetTribeIndex() const@plt>
    0x26a699b: mov    edx,DWORD PTR [rbx+0xc]
    0x26a699e: mov    rdi,r13
    0x26a69a1: mov    esi,eax
    0x26a69a3: mov    rcx,r15
    0x26a69a6: call   1f0bde0 <GameCore::Barbarian::ClansManager::GetRansomClanGoldCost(int, GameCore::PlayerTypes, GameCore::Unit::Instance*) const@plt>
    0x26a69ab: mov    ebp,eax
    0x26a69ad: mov    edx,DWORD PTR [rbx+0x8]
    0x26a69b0: mov    rdi,r13
    0x26a69b3: mov    rsi,r12
    0x26a69b6: call   1ea2790 <GameCore::Barbarian::ClansManager::GetOperationConversionPointChange(GameCore::Barbarian::Instance const&, GameCore::Player::Operations::Types::TypeHash) const@plt>
    0x26a69bb: mov    ebx,eax
    0x26a69bd: neg    ebx
    0x26a69bf: cmovl  ebx,eax
    0x26a69c2: mov    rdi,r14
    0x26a69c5: mov    esi,ebp
    0x26a69c7: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26a69cc: mov    rdi,r15
    0x26a69cf: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26a69d4: mov    rdi,rax
    0x26a69d7: call   1ea4a90 <GameCore::Definition::Unit::GetName() const@plt>
    0x26a69dc: mov    rdi,r14
    0x26a69df: mov    rsi,rax
    0x26a69e2: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x26a69e7: mov    rdi,r14
    0x26a69ea: mov    esi,ebx
    0x26a69ec: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26a69f1: mov    rax,r14
    0x26a69f4: add    rsp,0x8
    0x26a69f8: pop    rbx
    0x26a69f9: pop    r12
    0x26a69fb: pop    r13
    0x26a69fd: pop    r14
    0x26a69ff: pop    r15
    0x26a6a01: pop    rbp
    0x26a6a02: ret
    0x26a6a03: jmp    26a6a09
    0x26a6a05: jmp    26a6a09
    0x26a6a07: jmp    26a6a09
    0x26a6a09: mov    rbx,rax
    0x26a6a0c: mov    rdi,r14
    0x26a6a0f: call   1e2f960 <Localization::String::~String()@plt>
    0x26a6a14: mov    rdi,rbx
    0x26a6a17: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26a6950);
}

// XP2 pending 0x26a6a20
bool RansomClan::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x26a6a20: mov    al,0x1
    0x26a6a22: ret
    */
    xp2::unimplemented(0x26a6a20);
}

// XP2 pending 0x26a6a30
bool RansomClan::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x26a6a30: mov    al,0x1
    0x26a6a32: ret
    */
    xp2::unimplemented(0x26a6a30);
}

// XP2 pending 0x26a6b50
RansomClan::~RansomClan() {
    /* XP2 assembly
    0x26a6b50: push   rbx
    0x26a6b51: mov    rbx,rdi
    0x26a6b54: call   1f18cf0 <GameCore::Player::Operations::BaseHandler::~BaseHandler()@plt>
    0x26a6b59: mov    rdi,rbx
    0x26a6b5c: pop    rbx
    0x26a6b5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x26a6b50);
}

} // namespace xp2::GameCore::Player::Operations
