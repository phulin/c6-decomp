#include "xp2/GameCore/WorldBuilder/City/CommandCreateDistrict.hpp"
#include "xp2/GameCore/Player/CityID.hpp"

namespace xp2::GameCore::WorldBuilder::City {

// XP2 pending 0x2d59150
CommandCreateDistrict::CommandCreateDistrict() {
    /* XP2 assembly
    0x2d59150: push   r14
    0x2d59152: push   rbx
    0x2d59153: push   rax
    0x2d59154: mov    rbx,rdi
    0x2d59157: call   1e80e30 <GameCore::WorldBuilder::City::BaseCommand::BaseCommand()@plt>
    0x2d5915c: mov    rax,QWORD PTR [rip+0xdc7285]        # 3b203e8 <vtable for GameCore::WorldBuilder::City::CommandCreateDistrict+0x28ec0>
    0x2d59163: add    rax,0x10
    0x2d59167: mov    QWORD PTR [rbx],rax
    0x2d5916a: lea    rdi,[rbx+0x18]
    0x2d5916e: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d59173: add    rsp,0x8
    0x2d59177: pop    rbx
    0x2d59178: pop    r14
    0x2d5917a: ret
    0x2d5917b: mov    r14,rax
    0x2d5917e: mov    rdi,rbx
    0x2d59181: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d59186: mov    rdi,r14
    0x2d59189: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d59150);
}

// XP2 pending 0x2d59190
bool CommandCreateDistrict::Initialize(GameCore::Player::CityID kCity, GameCore::DistrictTypes eDistrict, unsigned int uiConstructionPercent, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d59190: push   rbp
    0x2d59191: push   r15
    0x2d59193: push   r14
    0x2d59195: push   r12
    0x2d59197: push   rbx
    0x2d59198: mov    r14,r8
    0x2d5919b: mov    r15d,ecx
    0x2d5919e: mov    r12d,edx
    0x2d591a1: mov    rbp,rsi
    0x2d591a4: mov    rbx,rdi
    0x2d591a7: mov    rdi,rbp
    0x2d591aa: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2d591af: test   rax,rax
    0x2d591b2: je     2d591df
    0x2d591b4: lea    rdi,[rbx+0x8]
    0x2d591b8: mov    rsi,rbp
    0x2d591bb: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x2d591c0: mov    edi,r12d
    0x2d591c3: call   1e28220 <GameCore::Types::GetIndex(GameCore::DistrictTypes)@plt>
    0x2d591c8: mov    DWORD PTR [rbx+0x10],eax
    0x2d591cb: cmp    eax,0xffffffff
    0x2d591ce: je     2d591df
    0x2d591d0: mov    DWORD PTR [rbx+0x14],r15d
    0x2d591d4: mov    rax,QWORD PTR [r14]
    0x2d591d7: mov    QWORD PTR [rbx+0x18],rax
    0x2d591db: mov    al,0x1
    0x2d591dd: jmp    2d591e1
    0x2d591df: xor    eax,eax
    0x2d591e1: pop    rbx
    0x2d591e2: pop    r12
    0x2d591e4: pop    r14
    0x2d591e6: pop    r15
    0x2d591e8: pop    rbp
    0x2d591e9: ret
    */
    xp2::unimplemented(0x2d59190);
}

// XP2 pending 0x2d591f0
const char * CommandCreateDistrict::GetName() const {
    /* XP2 assembly
    0x2d591f0: lea    rax,[rip+0x230085]        # 2f8927c <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x25c>
    0x2d591f7: ret
    */
    xp2::unimplemented(0x2d591f0);
}

// XP2 pending 0x2d59200
bool CommandCreateDistrict::CanRedo() const {
    /* XP2 assembly
    0x2d59200: mov    al,0x1
    0x2d59202: ret
    */
    xp2::unimplemented(0x2d59200);
}

// XP2 pending 0x2d59210
bool CommandCreateDistrict::Redo() {
    /* XP2 assembly
    0x2d59210: push   r14
    0x2d59212: push   rbx
    0x2d59213: sub    rsp,0x68
    0x2d59217: mov    rbx,rdi
    0x2d5921a: mov    r14,rsp
    0x2d5921d: mov    rdi,r14
    0x2d59220: call   1eb2a40 <GameCore::Requirements::Results::Results()@plt>
    0x2d59225: mov    esi,0x1
    0x2d5922a: mov    rdi,rbx
    0x2d5922d: mov    rdx,r14
    0x2d59230: call   1e0bf00 <GameCore::WorldBuilder::City::CommandCreateDistrict::Apply(GameCore::WorldBuilder::Command::ApplyTypes, GameCore::Requirements::Results&)@plt>
    0x2d59235: add    rsp,0x68
    0x2d59239: pop    rbx
    0x2d5923a: pop    r14
    0x2d5923c: ret
    */
    xp2::unimplemented(0x2d59210);
}

// XP2 pending 0x2d59240
bool CommandCreateDistrict::Apply(GameCore::WorldBuilder::Command::ApplyTypes eType, xp2::Type<"GameCore::Requirements::Results"> & kResults) {
    /* XP2 assembly
    0x2d59240: push   rbp
    0x2d59241: push   r15
    0x2d59243: push   r14
    0x2d59245: push   r12
    0x2d59247: push   rbx
    0x2d59248: sub    rsp,0x10
    0x2d5924c: mov    r15,rdx
    0x2d5924f: mov    ebp,esi
    0x2d59251: mov    rbx,rdi
    0x2d59254: call   1ee91c0 <GameCore::WorldBuilder::City::BaseCommand::GetCity()@plt>
    0x2d59259: mov    r14,rax
    0x2d5925c: test   r14,r14
    0x2d5925f: je     2d592d0
    0x2d59261: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2d59266: mov    esi,DWORD PTR [rbx+0x10]
    0x2d59269: mov    rdi,rax
    0x2d5926c: call   1e008d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::Find(unsigned int) const@plt>
    0x2d59271: test   rax,rax
    0x2d59274: je     2d592d0
    0x2d59276: mov    rdi,r14
    0x2d59279: cmp    ebp,0x1
    0x2d5927c: jne    2d592d4
    0x2d5927e: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x2d59283: mov    esi,DWORD PTR [rbx+0x10]
    0x2d59286: lea    r12,[rbx+0x18]
    0x2d5928a: mov    DWORD PTR [rsp],0x0
    0x2d59291: xor    ebp,ebp
    0x2d59293: xor    r8d,r8d
    0x2d59296: xor    r9d,r9d
    0x2d59299: mov    rdi,rax
    0x2d5929c: mov    rdx,r12
    0x2d5929f: mov    rcx,r15
    0x2d592a2: call   1fa5290 <GameCore::City::BuildQueue::CanZone(GameCore::DistrictTypes, GameCore::PlotCoord const&, GameCore::Requirements::Results&, bool, bool, bool) const@plt>
    0x2d592a7: test   al,al
    0x2d592a9: je     2d592fa
    0x2d592ab: mov    rdi,r14
    0x2d592ae: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x2d592b3: mov    esi,DWORD PTR [rbx+0x10]
    0x2d592b6: mov    ecx,DWORD PTR [rbx+0x14]
    0x2d592b9: mov    rdi,rax
    0x2d592bc: mov    rdx,r12
    0x2d592bf: add    rsp,0x10
    0x2d592c3: pop    rbx
    0x2d592c4: pop    r12
    0x2d592c6: pop    r14
    0x2d592c8: pop    r15
    0x2d592ca: pop    rbp
    0x2d592cb: jmp    1eb94f0 <GameCore::City::BuildQueue::CreateDistrict(GameCore::DistrictTypes, GameCore::PlotCoord const&, int)@plt>
    0x2d592d0: xor    ebp,ebp
    0x2d592d2: jmp    2d592fa
    0x2d592d4: call   1f9d9d0 <GameCore::City::Instance::EditDistricts()@plt>
    0x2d592d9: mov    esi,DWORD PTR [rbx+0x10]
    0x2d592dc: mov    rdi,rax
    0x2d592df: call   1e83050 <GameCore::City::Districts::RemoveDistrict(GameCore::DistrictTypes)@plt>
    0x2d592e4: mov    rdi,r14
    0x2d592e7: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x2d592ec: mov    esi,DWORD PTR [rbx+0x10]
    0x2d592ef: mov    rdi,rax
    0x2d592f2: call   1f188b0 <GameCore::City::BuildQueue::RemoveDistrict(GameCore::DistrictTypes)@plt>
    0x2d592f7: mov    bpl,0x1
    0x2d592fa: mov    eax,ebp
    0x2d592fc: add    rsp,0x10
    0x2d59300: pop    rbx
    0x2d59301: pop    r12
    0x2d59303: pop    r14
    0x2d59305: pop    r15
    0x2d59307: pop    rbp
    0x2d59308: ret
    */
    xp2::unimplemented(0x2d59240);
}

// XP2 pending 0x2d59310
bool CommandCreateDistrict::CanUndo() const {
    /* XP2 assembly
    0x2d59310: jmp    1f5c8e0 <GameCore::WorldBuilder::City::BaseCommand::IsValidPlayer() const@plt>
    */
    xp2::unimplemented(0x2d59310);
}

// XP2 pending 0x2d59320
bool CommandCreateDistrict::Undo() {
    /* XP2 assembly
    0x2d59320: push   r14
    0x2d59322: push   rbx
    0x2d59323: sub    rsp,0x68
    0x2d59327: mov    rbx,rdi
    0x2d5932a: mov    r14,rsp
    0x2d5932d: mov    rdi,r14
    0x2d59330: call   1eb2a40 <GameCore::Requirements::Results::Results()@plt>
    0x2d59335: xor    esi,esi
    0x2d59337: mov    rdi,rbx
    0x2d5933a: mov    rdx,r14
    0x2d5933d: call   1e0bf00 <GameCore::WorldBuilder::City::CommandCreateDistrict::Apply(GameCore::WorldBuilder::Command::ApplyTypes, GameCore::Requirements::Results&)@plt>
    0x2d59342: add    rsp,0x68
    0x2d59346: pop    rbx
    0x2d59347: pop    r14
    0x2d59349: ret
    */
    xp2::unimplemented(0x2d59320);
}

// XP2 pending 0x2d5a910
CommandCreateDistrict::~CommandCreateDistrict() {
    /* XP2 assembly
    0x2d5a910: push   rbx
    0x2d5a911: mov    rbx,rdi
    0x2d5a914: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d5a919: mov    rdi,rbx
    0x2d5a91c: pop    rbx
    0x2d5a91d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d5a910);
}

// XP2 pending 0x2d5a930
unsigned int CommandCreateDistrict::GetType() const {
    /* XP2 assembly
    0x2d5a930: mov    eax,0x8d82feb7
    0x2d5a935: ret
    */
    xp2::unimplemented(0x2d5a930);
}

} // namespace xp2::GameCore::WorldBuilder::City
