#include "xp2/GameCore/WorldBuilder/City/CommandSetPlotOwner.hpp"
#include "xp2/GameCore/Player/CityID.hpp"

namespace xp2::GameCore::WorldBuilder::City {

// XP2 pending 0x2d58af0
CommandSetPlotOwner::CommandSetPlotOwner(GameCore::Player::CityID ePrevOwner, GameCore::Player::CityID eNewOwner, GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2d58af0: push   r15
    0x2d58af2: push   r14
    0x2d58af4: push   r13
    0x2d58af6: push   r12
    0x2d58af8: push   rbx
    0x2d58af9: sub    rsp,0x10
    0x2d58afd: mov    r15,rcx
    0x2d58b00: mov    r14,rsi
    0x2d58b03: mov    rbx,rdi
    0x2d58b06: lea    r12,[rsp+0x8]
    0x2d58b0b: mov    rdi,r12
    0x2d58b0e: mov    rsi,rdx
    0x2d58b11: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2d58b16: mov    rdi,rbx
    0x2d58b19: mov    rsi,r12
    0x2d58b1c: call   1f3c1a0 <GameCore::WorldBuilder::City::BaseCommand::BaseCommand(GameCore::Player::CityID)@plt>
    0x2d58b21: mov    rax,QWORD PTR [rip+0xdc2698]        # 3b1b1c0 <vtable for GameCore::WorldBuilder::City::CommandSetPlotOwner+0x23da0>
    0x2d58b28: add    rax,0x10
    0x2d58b2c: mov    QWORD PTR [rbx],rax
    0x2d58b2f: lea    r12,[rbx+0x10]
    0x2d58b33: mov    rdi,r12
    0x2d58b36: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2d58b3b: lea    r13,[rbx+0x18]
    0x2d58b3f: mov    rdi,r13
    0x2d58b42: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d58b47: test   r15,r15
    0x2d58b4a: je     2d58b5f
    0x2d58b4c: mov    rdi,rsp
    0x2d58b4f: mov    rsi,r15
    0x2d58b52: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d58b57: mov    rax,QWORD PTR [rsp]
    0x2d58b5b: mov    QWORD PTR [r13+0x0],rax
    0x2d58b5f: mov    rdi,r12
    0x2d58b62: mov    rsi,r14
    0x2d58b65: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x2d58b6a: add    rsp,0x10
    0x2d58b6e: pop    rbx
    0x2d58b6f: pop    r12
    0x2d58b71: pop    r13
    0x2d58b73: pop    r14
    0x2d58b75: pop    r15
    0x2d58b77: ret
    0x2d58b78: jmp    2d58b7a
    0x2d58b7a: mov    r14,rax
    0x2d58b7d: mov    rdi,rbx
    0x2d58b80: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d58b85: mov    rdi,r14
    0x2d58b88: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d58af0);
}

// XP2 pending 0x2d58b90
const char * CommandSetPlotOwner::GetName() const {
    /* XP2 assembly
    0x2d58b90: lea    rax,[rip+0x2306ab]        # 2f89242 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x222>
    0x2d58b97: ret
    */
    xp2::unimplemented(0x2d58b90);
}

// XP2 pending 0x2d58ba0
bool CommandSetPlotOwner::CanRedo() const {
    /* XP2 assembly
    0x2d58ba0: mov    al,0x1
    0x2d58ba2: ret
    */
    xp2::unimplemented(0x2d58ba0);
}

// XP2 pending 0x2d58bb0
bool CommandSetPlotOwner::Redo() {
    /* XP2 assembly
    0x2d58bb0: mov    esi,0x1
    0x2d58bb5: jmp    1e6ea60 <GameCore::WorldBuilder::City::CommandSetPlotOwner::Apply(GameCore::WorldBuilder::Command::ApplyTypes)@plt>
    */
    xp2::unimplemented(0x2d58bb0);
}

// XP2 pending 0x2d58bc0
bool CommandSetPlotOwner::Apply(GameCore::WorldBuilder::Command::ApplyTypes eType) {
    /* XP2 assembly
    0x2d58bc0: push   rbp
    0x2d58bc1: push   r14
    0x2d58bc3: push   rbx
    0x2d58bc4: sub    rsp,0x10
    0x2d58bc8: mov    ebp,esi
    0x2d58bca: mov    rbx,rdi
    0x2d58bcd: mov    rdi,rsp
    0x2d58bd0: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2d58bd5: test   ebp,ebp
    0x2d58bd7: je     2d58bdf
    0x2d58bd9: lea    rsi,[rbx+0x8]
    0x2d58bdd: jmp    2d58be3
    0x2d58bdf: lea    rsi,[rbx+0x10]
    0x2d58be3: mov    rdi,rsp
    0x2d58be6: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x2d58beb: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d58bf0: mov    rcx,QWORD PTR [rax]
    0x2d58bf3: add    rbx,0x18
    0x2d58bf7: mov    rdi,rax
    0x2d58bfa: mov    rsi,rbx
    0x2d58bfd: call   QWORD PTR [rcx+0x70]
    0x2d58c00: mov    rbx,rax
    0x2d58c03: test   rbx,rbx
    0x2d58c06: je     2d58ca5
    0x2d58c0c: mov    rdi,rsp
    0x2d58c0f: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d58c14: mov    ebp,eax
    0x2d58c16: mov    rax,QWORD PTR [rbx]
    0x2d58c19: mov    rdi,rbx
    0x2d58c1c: call   QWORD PTR [rax+0x38]
    0x2d58c1f: mov    rdi,rax
    0x2d58c22: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x2d58c27: cmp    ebp,0xffffffff
    0x2d58c2a: je     2d58ca0
    0x2d58c2c: cmp    eax,0xffffffff
    0x2d58c2f: jne    2d58ca5
    0x2d58c31: mov    rdi,rsp
    0x2d58c34: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2d58c39: test   rax,rax
    0x2d58c3c: je     2d58ca5
    0x2d58c3e: mov    r14,rsp
    0x2d58c41: mov    rdi,r14
    0x2d58c44: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d58c49: mov    ebp,eax
    0x2d58c4b: mov    rdi,r14
    0x2d58c4e: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d58c53: mov    rdi,rbx
    0x2d58c56: mov    esi,ebp
    0x2d58c58: mov    edx,eax
    0x2d58c5a: call   1fb8f68 <GameCore::Map::Plot::Instance::SetOwner(GameCore::PlayerTypes, unsigned int)@plt>
    0x2d58c5f: mov    rax,QWORD PTR [rbx]
    0x2d58c62: mov    rdi,rbx
    0x2d58c65: call   QWORD PTR [rax+0x38]
    0x2d58c68: lea    rbp,[rsp+0x8]
    0x2d58c6d: mov    rdi,rbp
    0x2d58c70: mov    rsi,rax
    0x2d58c73: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2d58c78: mov    rdi,rbp
    0x2d58c7b: mov    rsi,r14
    0x2d58c7e: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x2d58c83: mov    bpl,0x1
    0x2d58c86: test   al,al
    0x2d58c88: je     2d58ca7
    0x2d58c8a: mov    rax,QWORD PTR [rbx]
    0x2d58c8d: mov    rdi,rbx
    0x2d58c90: call   QWORD PTR [rax+0x40]
    0x2d58c93: mov    rsi,rsp
    0x2d58c96: mov    rdi,rax
    0x2d58c99: call   1f5a6f0 <GameCore::Map::Plot::CityAttributes::SetWorkingCity(GameCore::Player::ComponentID const&)@plt>
    0x2d58c9e: jmp    2d58ca7
    0x2d58ca0: cmp    eax,0xffffffff
    0x2d58ca3: je     2d58cb2
    0x2d58ca5: xor    ebp,ebp
    0x2d58ca7: mov    eax,ebp
    0x2d58ca9: add    rsp,0x10
    0x2d58cad: pop    rbx
    0x2d58cae: pop    r14
    0x2d58cb0: pop    rbp
    0x2d58cb1: ret
    0x2d58cb2: mov    esi,0xffffffff
    0x2d58cb7: xor    edx,edx
    0x2d58cb9: mov    rdi,rbx
    0x2d58cbc: call   1fb8f68 <GameCore::Map::Plot::Instance::SetOwner(GameCore::PlayerTypes, unsigned int)@plt>
    0x2d58cc1: mov    bpl,0x1
    0x2d58cc4: jmp    2d58ca7
    */
    xp2::unimplemented(0x2d58bc0);
}

// XP2 pending 0x2d58cd0
bool CommandSetPlotOwner::CanUndo() const {
    /* XP2 assembly
    0x2d58cd0: jmp    1f5c8e0 <GameCore::WorldBuilder::City::BaseCommand::IsValidPlayer() const@plt>
    */
    xp2::unimplemented(0x2d58cd0);
}

// XP2 pending 0x2d58ce0
bool CommandSetPlotOwner::Undo() {
    /* XP2 assembly
    0x2d58ce0: xor    esi,esi
    0x2d58ce2: jmp    1e6ea60 <GameCore::WorldBuilder::City::CommandSetPlotOwner::Apply(GameCore::WorldBuilder::Command::ApplyTypes)@plt>
    */
    xp2::unimplemented(0x2d58ce0);
}

// XP2 pending 0x2d5a880
CommandSetPlotOwner::~CommandSetPlotOwner() {
    /* XP2 assembly
    0x2d5a880: push   rbx
    0x2d5a881: mov    rbx,rdi
    0x2d5a884: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d5a889: mov    rdi,rbx
    0x2d5a88c: pop    rbx
    0x2d5a88d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d5a880);
}

// XP2 pending 0x2d5a8a0
unsigned int CommandSetPlotOwner::GetType() const {
    /* XP2 assembly
    0x2d5a8a0: mov    eax,0xd148249e
    0x2d5a8a5: ret
    */
    xp2::unimplemented(0x2d5a8a0);
}

} // namespace xp2::GameCore::WorldBuilder::City
