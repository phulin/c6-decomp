#include "xp2/GameCore/Unit/Operations/functions.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2d97f20
const GameCore::Definition::ImprovementReference GetImprovementReference(GameCore::ImprovementTypes eImprovementType) {
    /* XP2 assembly
    0x2d97f20: push   rbx
    0x2d97f21: sub    rsp,0x10
    0x2d97f25: mov    eax,edi
    0x2d97f27: lea    rbx,[rsp+0x8]
    0x2d97f2c: mov    rdi,rbx
    0x2d97f2f: mov    esi,eax
    0x2d97f31: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2d97f36: mov    rdi,rbx
    0x2d97f39: call   1e0e2a0 <GameCore::HashID::IsIndex() const@plt>
    0x2d97f3e: test   al,al
    0x2d97f40: je     2d97f55
    0x2d97f42: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x2d97f47: mov    esi,DWORD PTR [rsp+0x8]
    0x2d97f4b: mov    rdi,rax
    0x2d97f4e: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x2d97f53: jmp    2d97f78
    0x2d97f55: lea    rdi,[rsp+0x8]
    0x2d97f5a: call   1ef1160 <GameCore::HashID::IsValid() const@plt>
    0x2d97f5f: test   al,al
    0x2d97f61: je     2d97f76
    0x2d97f63: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x2d97f68: mov    esi,DWORD PTR [rsp+0x8]
    0x2d97f6c: mov    rdi,rax
    0x2d97f6f: call   1e4a8e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::Find(unsigned int) const@plt>
    0x2d97f74: jmp    2d97f78
    0x2d97f76: xor    eax,eax
    0x2d97f78: add    rsp,0x10
    0x2d97f7c: pop    rbx
    0x2d97f7d: ret
    */
    xp2::unimplemented(0x2d97f20);
}

} // namespace xp2::GameCore::Unit::Operations
