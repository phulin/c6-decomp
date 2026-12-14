#include "xp2/GameCore/WorldBuilder/City/CommandRemoveDistrict.hpp"
#include "xp2/GameCore/Player/CityID.hpp"

namespace xp2::GameCore::WorldBuilder::City {

// XP2 pending 0x2d59350
CommandRemoveDistrict::CommandRemoveDistrict() {
    /* XP2 assembly
    0x2d59350: push   r14
    0x2d59352: push   rbx
    0x2d59353: push   rax
    0x2d59354: mov    rbx,rdi
    0x2d59357: call   1e80e30 <GameCore::WorldBuilder::City::BaseCommand::BaseCommand()@plt>
    0x2d5935c: mov    rax,QWORD PTR [rip+0xdb217d]        # 3b0b4e0 <vtable for GameCore::WorldBuilder::City::CommandRemoveDistrict+0x13f60>
    0x2d59363: add    rax,0x10
    0x2d59367: mov    QWORD PTR [rbx],rax
    0x2d5936a: lea    rdi,[rbx+0x18]
    0x2d5936e: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d59373: add    rsp,0x8
    0x2d59377: pop    rbx
    0x2d59378: pop    r14
    0x2d5937a: ret
    0x2d5937b: mov    r14,rax
    0x2d5937e: mov    rdi,rbx
    0x2d59381: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d59386: mov    rdi,r14
    0x2d59389: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d59350);
}

// XP2 pending 0x2d59390
bool CommandRemoveDistrict::Initialize(GameCore::Player::CityID kCity, GameCore::DistrictTypes eDistrict) {
    /* XP2 assembly
    0x2d59390: push   rbp
    0x2d59391: push   r15
    0x2d59393: push   r14
    0x2d59395: push   rbx
    0x2d59396: push   rax
    0x2d59397: mov    r14d,edx
    0x2d5939a: mov    rbx,rsi
    0x2d5939d: mov    r15,rdi
    0x2d593a0: mov    rdi,rbx
    0x2d593a3: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2d593a8: mov    rbp,rax
    0x2d593ab: test   rbp,rbp
    0x2d593ae: je     2d5945a
    0x2d593b4: lea    rdi,[r15+0x8]
    0x2d593b8: mov    rsi,rbx
    0x2d593bb: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x2d593c0: mov    edi,r14d
    0x2d593c3: call   1e28220 <GameCore::Types::GetIndex(GameCore::DistrictTypes)@plt>
    0x2d593c8: mov    DWORD PTR [r15+0x10],eax
    0x2d593cc: cmp    eax,0xffffffff
    0x2d593cf: je     2d5945a
    0x2d593d5: mov    rdi,rbp
    0x2d593d8: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x2d593dd: mov    esi,DWORD PTR [r15+0x10]
    0x2d593e1: mov    edx,0x1
    0x2d593e6: xor    ecx,ecx
    0x2d593e8: mov    rdi,rax
    0x2d593eb: call   1fb9640 <GameCore::City::Districts::HasDistrict(GameCore::DistrictTypes, bool, bool) const@plt>
    0x2d593f0: test   al,al
    0x2d593f2: je     2d593fe
    0x2d593f4: mov    DWORD PTR [r15+0x14],0x64
    0x2d593fc: jmp    2d5942c
    0x2d593fe: mov    rdi,rbp
    0x2d59401: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x2d59406: mov    rdi,rax
    0x2d59409: mov    esi,r14d
    0x2d5940c: call   1f27f30 <GameCore::City::BuildQueue::HasProductionProgress(GameCore::DistrictTypes) const@plt>
    0x2d59411: test   al,al
    0x2d59413: je     2d5945a
    0x2d59415: mov    rdi,rbp
    0x2d59418: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x2d5941d: mov    rdi,rax
    0x2d59420: mov    esi,r14d
    0x2d59423: call   1f8a160 <GameCore::City::BuildQueue::GetPercentComplete(GameCore::DistrictTypes) const@plt>
    0x2d59428: mov    DWORD PTR [r15+0x14],eax
    0x2d5942c: mov    rdi,rbp
    0x2d5942f: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x2d59434: xor    edx,edx
    0x2d59436: mov    rdi,rax
    0x2d59439: mov    esi,r14d
    0x2d5943c: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x2d59441: mov    bpl,0x1
    0x2d59444: test   rax,rax
    0x2d59447: je     2d5945c
    0x2d59449: mov    rdi,rax
    0x2d5944c: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x2d59451: mov    rax,QWORD PTR [rax]
    0x2d59454: mov    QWORD PTR [r15+0x18],rax
    0x2d59458: jmp    2d5945c
    0x2d5945a: xor    ebp,ebp
    0x2d5945c: mov    eax,ebp
    0x2d5945e: add    rsp,0x8
    0x2d59462: pop    rbx
    0x2d59463: pop    r14
    0x2d59465: pop    r15
    0x2d59467: pop    rbp
    0x2d59468: ret
    */
    xp2::unimplemented(0x2d59390);
}

// XP2 pending 0x2d59470
const char * CommandRemoveDistrict::GetName() const {
    /* XP2 assembly
    0x2d59470: lea    rax,[rip+0x22fe1a]        # 2f89291 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x271>
    0x2d59477: ret
    */
    xp2::unimplemented(0x2d59470);
}

// XP2 pending 0x2d59480
bool CommandRemoveDistrict::CanRedo() const {
    /* XP2 assembly
    0x2d59480: mov    al,0x1
    0x2d59482: ret
    */
    xp2::unimplemented(0x2d59480);
}

// XP2 pending 0x2d59490
bool CommandRemoveDistrict::Redo() {
    /* XP2 assembly
    0x2d59490: mov    esi,0x1
    0x2d59495: jmp    1e354e0 <GameCore::WorldBuilder::City::CommandRemoveDistrict::Apply(GameCore::WorldBuilder::Command::ApplyTypes)@plt>
    */
    xp2::unimplemented(0x2d59490);
}

// XP2 pending 0x2d594a0
bool CommandRemoveDistrict::Apply(GameCore::WorldBuilder::Command::ApplyTypes eType) {
    /* XP2 assembly
    0x2d594a0: push   rbp
    0x2d594a1: push   r15
    0x2d594a3: push   r14
    0x2d594a5: push   rbx
    0x2d594a6: sub    rsp,0x78
    0x2d594aa: mov    ebp,esi
    0x2d594ac: mov    rbx,rdi
    0x2d594af: call   1ee91c0 <GameCore::WorldBuilder::City::BaseCommand::GetCity()@plt>
    0x2d594b4: mov    r14,rax
    0x2d594b7: test   r14,r14
    0x2d594ba: je     2d5955e
    0x2d594c0: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2d594c5: mov    esi,DWORD PTR [rbx+0x10]
    0x2d594c8: mov    rdi,rax
    0x2d594cb: call   1e008d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::Find(unsigned int) const@plt>
    0x2d594d0: test   rax,rax
    0x2d594d3: je     2d5955e
    0x2d594d9: cmp    ebp,0x1
    0x2d594dc: jne    2d59508
    0x2d594de: mov    rdi,r14
    0x2d594e1: call   1f9d9d0 <GameCore::City::Instance::EditDistricts()@plt>
    0x2d594e6: mov    esi,DWORD PTR [rbx+0x10]
    0x2d594e9: mov    rdi,rax
    0x2d594ec: call   1e83050 <GameCore::City::Districts::RemoveDistrict(GameCore::DistrictTypes)@plt>
    0x2d594f1: mov    rdi,r14
    0x2d594f4: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x2d594f9: mov    esi,DWORD PTR [rbx+0x10]
    0x2d594fc: mov    rdi,rax
    0x2d594ff: call   1f188b0 <GameCore::City::BuildQueue::RemoveDistrict(GameCore::DistrictTypes)@plt>
    0x2d59504: mov    al,0x1
    0x2d59506: jmp    2d59560
    0x2d59508: lea    rbp,[rsp+0x10]
    0x2d5950d: mov    rdi,rbp
    0x2d59510: call   1eb2a40 <GameCore::Requirements::Results::Results()@plt>
    0x2d59515: mov    rdi,r14
    0x2d59518: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x2d5951d: mov    esi,DWORD PTR [rbx+0x10]
    0x2d59520: lea    r15,[rbx+0x18]
    0x2d59524: mov    DWORD PTR [rsp],0x0
    0x2d5952b: xor    r8d,r8d
    0x2d5952e: xor    r9d,r9d
    0x2d59531: mov    rdi,rax
    0x2d59534: mov    rdx,r15
    0x2d59537: mov    rcx,rbp
    0x2d5953a: call   1fa5290 <GameCore::City::BuildQueue::CanZone(GameCore::DistrictTypes, GameCore::PlotCoord const&, GameCore::Requirements::Results&, bool, bool, bool) const@plt>
    0x2d5953f: test   al,al
    0x2d59541: je     2d5955e
    0x2d59543: mov    rdi,r14
    0x2d59546: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x2d5954b: mov    esi,DWORD PTR [rbx+0x10]
    0x2d5954e: mov    ecx,DWORD PTR [rbx+0x14]
    0x2d59551: mov    rdi,rax
    0x2d59554: mov    rdx,r15
    0x2d59557: call   1eb94f0 <GameCore::City::BuildQueue::CreateDistrict(GameCore::DistrictTypes, GameCore::PlotCoord const&, int)@plt>
    0x2d5955c: jmp    2d59560
    0x2d5955e: xor    eax,eax
    0x2d59560: add    rsp,0x78
    0x2d59564: pop    rbx
    0x2d59565: pop    r14
    0x2d59567: pop    r15
    0x2d59569: pop    rbp
    0x2d5956a: ret
    */
    xp2::unimplemented(0x2d594a0);
}

// XP2 pending 0x2d59570
bool CommandRemoveDistrict::CanUndo() const {
    /* XP2 assembly
    0x2d59570: jmp    1f5c8e0 <GameCore::WorldBuilder::City::BaseCommand::IsValidPlayer() const@plt>
    */
    xp2::unimplemented(0x2d59570);
}

// XP2 pending 0x2d59580
bool CommandRemoveDistrict::Undo() {
    /* XP2 assembly
    0x2d59580: xor    esi,esi
    0x2d59582: jmp    1e354e0 <GameCore::WorldBuilder::City::CommandRemoveDistrict::Apply(GameCore::WorldBuilder::Command::ApplyTypes)@plt>
    */
    xp2::unimplemented(0x2d59580);
}

// XP2 pending 0x2d5a940
CommandRemoveDistrict::~CommandRemoveDistrict() {
    /* XP2 assembly
    0x2d5a940: push   rbx
    0x2d5a941: mov    rbx,rdi
    0x2d5a944: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d5a949: mov    rdi,rbx
    0x2d5a94c: pop    rbx
    0x2d5a94d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d5a940);
}

// XP2 pending 0x2d5a960
unsigned int CommandRemoveDistrict::GetType() const {
    /* XP2 assembly
    0x2d5a960: mov    eax,0xefc40eea
    0x2d5a965: ret
    */
    xp2::unimplemented(0x2d5a960);
}

} // namespace xp2::GameCore::WorldBuilder::City
