#include "xp2/GameCore/Player/Operations/HireClan.hpp"

namespace xp2::GameCore::Player::Operations {

// XP2 pending 0x26a5620
xp2::Type<"Localization::String"> HireClan::GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const {
    /* XP2 assembly
    0x26a5620: push   rbp
    0x26a5621: push   r15
    0x26a5623: push   r14
    0x26a5625: push   r13
    0x26a5627: push   r12
    0x26a5629: push   rbx
    0x26a562a: sub    rsp,0x18
    0x26a562e: mov    r13,rdx
    0x26a5631: mov    r12,rsi
    0x26a5634: mov    r15,rdi
    0x26a5637: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x26a563c: mov    rdi,rax
    0x26a563f: call   1e32b20 <GameCore::Barbarian::Manager::GetClansManager() const@plt>
    0x26a5644: mov    rbx,rax
    0x26a5647: mov    rdi,rbx
    0x26a564a: mov    rsi,r13
    0x26a564d: call   1e1f760 <GameCore::Barbarian::ClansManager::SelectBestTribeHireUnit(GameCore::Barbarian::Instance const&) const@plt>
    0x26a5652: mov    ebp,eax
    0x26a5654: mov    rdi,r13
    0x26a5657: call   1e8b820 <GameCore::Barbarian::Instance::GetTribeIndex() const@plt>
    0x26a565c: mov    edx,DWORD PTR [r12+0xc]
    0x26a5661: mov    rdi,rbx
    0x26a5664: mov    esi,eax
    0x26a5666: mov    ecx,ebp
    0x26a5668: call   1e28760 <GameCore::Barbarian::ClansManager::GetHireClanGoldCost(int, GameCore::PlayerTypes, GameCore::UnitTypes) const@plt>
    0x26a566d: mov    r14d,eax
    0x26a5670: mov    edx,DWORD PTR [r12+0x8]
    0x26a5675: mov    rdi,rbx
    0x26a5678: mov    rsi,r13
    0x26a567b: call   1ed5ef0 <GameCore::Barbarian::ClansManager::GetOperationInterval(GameCore::Barbarian::Instance const&, GameCore::Player::Operations::Types::TypeHash) const@plt>
    0x26a5680: mov    DWORD PTR [rsp+0x4],eax
    0x26a5684: mov    QWORD PTR [rsp+0x8],r12
    0x26a5689: mov    edx,DWORD PTR [r12+0x8]
    0x26a568e: mov    rdi,rbx
    0x26a5691: mov    rsi,r13
    0x26a5694: call   1ea2790 <GameCore::Barbarian::ClansManager::GetOperationConversionPointChange(GameCore::Barbarian::Instance const&, GameCore::Player::Operations::Types::TypeHash) const@plt>
    0x26a5699: mov    ebx,eax
    0x26a569b: lea    rsi,[rip+0x85d964]        # 2f03006 <typeinfo name for GameCore::Player::Operations::BribeClan+0x56>
    0x26a56a2: mov    rdi,r15
    0x26a56a5: call   1f58800 <Localization::String::String(char const*)@plt>
    0x26a56aa: mov    rdi,r15
    0x26a56ad: mov    esi,r14d
    0x26a56b0: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26a56b5: mov    esi,ebx
    0x26a56b7: neg    esi
    0x26a56b9: cmovl  esi,ebx
    0x26a56bc: mov    rdi,r15
    0x26a56bf: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26a56c4: mov    rdi,r15
    0x26a56c7: mov    esi,DWORD PTR [rsp+0x4]
    0x26a56cb: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26a56d0: cmp    ebp,0xffffffff
    0x26a56d3: je     26a5749
    0x26a56d5: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26a56da: mov    rdi,rax
    0x26a56dd: mov    esi,ebp
    0x26a56df: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x26a56e4: test   rax,rax
    0x26a56e7: je     26a5749
    0x26a56e9: mov    rdi,rax
    0x26a56ec: call   1ea4a90 <GameCore::Definition::Unit::GetName() const@plt>
    0x26a56f1: mov    rdi,r15
    0x26a56f4: mov    rsi,rax
    0x26a56f7: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x26a56fc: xor    edx,edx
    0x26a56fe: mov    rdi,QWORD PTR [rsp+0x8]
    0x26a5703: mov    rsi,r13
    0x26a5706: call   1e63100 <GameCore::Player::Operations::HireClan::FindSpawnPlot(GameCore::Barbarian::Instance const&, GameCore::Unit::Instance*) const@plt>
    0x26a570b: test   rax,rax
    0x26a570e: je     26a5749
    0x26a5710: mov    rcx,QWORD PTR [rax]
    0x26a5713: mov    rdi,rax
    0x26a5716: call   QWORD PTR [rcx+0x38]
    0x26a5719: lea    rdi,[rsp+0x10]
    0x26a571e: mov    rsi,rax
    0x26a5721: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x26a5726: lea    rdi,[rsp+0x10]
    0x26a572b: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x26a5730: test   rax,rax
    0x26a5733: je     26a5749
    0x26a5735: mov    rcx,QWORD PTR [rax]
    0x26a5738: mov    rdi,rax
    0x26a573b: call   QWORD PTR [rcx+0x30]
    0x26a573e: mov    rdi,r15
    0x26a5741: mov    rsi,rax
    0x26a5744: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x26a5749: mov    rax,r15
    0x26a574c: add    rsp,0x18
    0x26a5750: pop    rbx
    0x26a5751: pop    r12
    0x26a5753: pop    r13
    0x26a5755: pop    r14
    0x26a5757: pop    r15
    0x26a5759: pop    rbp
    0x26a575a: ret
    0x26a575b: jmp    26a5763
    0x26a575d: jmp    26a5763
    0x26a575f: jmp    26a5763
    0x26a5761: jmp    26a5763
    0x26a5763: mov    rdi,r15
    0x26a5766: mov    rbx,rax
    0x26a5769: call   1e2f960 <Localization::String::~String()@plt>
    0x26a576e: mov    rdi,rbx
    0x26a5771: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26a5620);
}

// XP2 pending 0x26a5780
bool HireClan::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x26a5780: mov    al,0x1
    0x26a5782: ret
    */
    xp2::unimplemented(0x26a5780);
}

// XP2 pending 0x26a5790
bool HireClan::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x26a5790: mov    al,0x1
    0x26a5792: ret
    */
    xp2::unimplemented(0x26a5790);
}

// XP2 pending 0x26a58b0
HireClan::~HireClan() {
    /* XP2 assembly
    0x26a58b0: push   rbx
    0x26a58b1: mov    rbx,rdi
    0x26a58b4: call   1f18cf0 <GameCore::Player::Operations::BaseHandler::~BaseHandler()@plt>
    0x26a58b9: mov    rdi,rbx
    0x26a58bc: pop    rbx
    0x26a58bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x26a58b0);
}

} // namespace xp2::GameCore::Player::Operations
