#include "xp2/GameCore/Unit/Commands/RaidClan.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2d90b00
xp2::Type<"Localization::String"> RaidClan::GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2d90b00: push   rbp
    0x2d90b01: push   r15
    0x2d90b03: push   r14
    0x2d90b05: push   r13
    0x2d90b07: push   r12
    0x2d90b09: push   rbx
    0x2d90b0a: sub    rsp,0x18
    0x2d90b0e: mov    rbp,rcx
    0x2d90b11: mov    r15d,edx
    0x2d90b14: mov    rbx,rdi
    0x2d90b17: call   1ec0ff0 <GameCore::Unit::Commands::BaseHandler::GetCommandHelpText(GameCore::PlayerTypes, GameCore::Unit::Instance const*) const@plt>
    0x2d90b1c: mov    rdi,rbp
    0x2d90b1f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d90b24: lea    rdi,[rsp+0x8]
    0x2d90b29: mov    rsi,rax
    0x2d90b2c: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d90b31: lea    rdi,[rsp+0x8]
    0x2d90b36: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d90b3b: test   al,al
    0x2d90b3d: je     2d90c0d
    0x2d90b43: call   1ecd3b0 <GameCore::Barbarian::Manager::Edit()@plt>
    0x2d90b48: mov    r14,rax
    0x2d90b4b: lea    rdi,[rsp+0x10]
    0x2d90b50: lea    rsi,[rsp+0x8]
    0x2d90b55: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d90b5a: lea    rsi,[rsp+0x10]
    0x2d90b5f: mov    rdi,r14
    0x2d90b62: call   1ea3610 <GameCore::Barbarian::Manager::GetTribeByCampLocation(GameCore::PlotCoord)@plt>
    0x2d90b67: mov    r12,rax
    0x2d90b6a: test   r12,r12
    0x2d90b6d: je     2d90c0d
    0x2d90b73: call   1f29f90 <GameCore::Definitions::GetBarbarianTribeDefinitions()@plt>
    0x2d90b78: mov    rbp,rax
    0x2d90b7b: mov    rdi,r12
    0x2d90b7e: call   1e4ccb0 <GameCore::Barbarian::Instance::GetTribeType() const@plt>
    0x2d90b83: mov    rdi,rbp
    0x2d90b86: mov    esi,eax
    0x2d90b88: call   1e077b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::At(unsigned int) const@plt>
    0x2d90b8d: mov    rbp,rax
    0x2d90b90: test   rbp,rbp
    0x2d90b93: je     2d90c0d
    0x2d90b95: mov    esi,0xbe5fbb29
    0x2d90b9a: mov    rdi,rbp
    0x2d90b9d: call   1e99bc0 <GameCore::Definition::IProperties::GetProperty(unsigned int) const@plt>
    0x2d90ba2: mov    rdi,rax
    0x2d90ba5: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2d90baa: mov    DWORD PTR [rsp+0x4],eax
    0x2d90bae: mov    esi,0xcce287cb
    0x2d90bb3: mov    rdi,rbp
    0x2d90bb6: call   1e99bc0 <GameCore::Definition::IProperties::GetProperty(unsigned int) const@plt>
    0x2d90bbb: mov    rdi,rax
    0x2d90bbe: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2d90bc3: mov    r13d,eax
    0x2d90bc6: mov    rdi,r14
    0x2d90bc9: call   1e32b20 <GameCore::Barbarian::Manager::GetClansManager() const@plt>
    0x2d90bce: mov    rbp,rax
    0x2d90bd1: mov    rdi,r12
    0x2d90bd4: call   1e8b820 <GameCore::Barbarian::Instance::GetTribeIndex() const@plt>
    0x2d90bd9: mov    rdi,rbp
    0x2d90bdc: mov    esi,eax
    0x2d90bde: mov    edx,r15d
    0x2d90be1: call   1e6f980 <GameCore::Barbarian::ClansManager::GetRaidClanGoldReward(int, GameCore::PlayerTypes) const@plt>
    0x2d90be6: mov    rdi,rbx
    0x2d90be9: mov    esi,eax
    0x2d90beb: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d90bf0: mov    esi,r13d
    0x2d90bf3: neg    esi
    0x2d90bf5: cmovl  esi,r13d
    0x2d90bf9: mov    rdi,rbx
    0x2d90bfc: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d90c01: mov    rdi,rbx
    0x2d90c04: mov    esi,DWORD PTR [rsp+0x4]
    0x2d90c08: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d90c0d: mov    rax,rbx
    0x2d90c10: add    rsp,0x18
    0x2d90c14: pop    rbx
    0x2d90c15: pop    r12
    0x2d90c17: pop    r13
    0x2d90c19: pop    r14
    0x2d90c1b: pop    r15
    0x2d90c1d: pop    rbp
    0x2d90c1e: ret
    0x2d90c1f: jmp    2d90c29
    0x2d90c21: jmp    2d90c29
    0x2d90c23: jmp    2d90c29
    0x2d90c25: jmp    2d90c29
    0x2d90c27: jmp    2d90c29
    0x2d90c29: mov    rbp,rax
    0x2d90c2c: mov    rdi,rbx
    0x2d90c2f: call   1e2f960 <Localization::String::~String()@plt>
    0x2d90c34: mov    rdi,rbp
    0x2d90c37: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d90b00);
}

// XP2 pending 0x2d90c90
RaidClan::~RaidClan() {
    /* XP2 assembly
    0x2d90c90: push   rbx
    0x2d90c91: mov    rbx,rdi
    0x2d90c94: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d90c99: mov    rdi,rbx
    0x2d90c9c: pop    rbx
    0x2d90c9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d90c90);
}

} // namespace xp2::GameCore::Unit::Commands
