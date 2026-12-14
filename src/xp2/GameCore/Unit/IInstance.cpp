#include "xp2/GameCore/Unit/IInstance.hpp"

namespace xp2::GameCore::Unit {

// XP2 pending 0x2c1c590
// XP2 pending 0x2c1c630
IInstance::~IInstance() {
    /* XP2 assembly
    0x2c1c590: push   rbx
    0x2c1c591: mov    rbx,rdi
    0x2c1c594: mov    rax,QWORD PTR [rip+0xef9265]        # 3b15800 <vtable for GameCore::Unit::IInstance+0x30070>
    0x2c1c59b: add    rax,0x10
    0x2c1c59f: mov    QWORD PTR [rbx],rax
    0x2c1c5a2: lea    rdi,[rbx+0x250]
    0x2c1c5a9: call   1e9a1f0 <FAutoVariable<bool, GameCore::Unit::IInstance>::~FAutoVariable()@plt>
    0x2c1c5ae: lea    rdi,[rbx+0x1e8]
    0x2c1c5b5: call   1ef5240 <FAutoVariable<Data::TypedVariantMap, GameCore::Unit::IInstance>::~FAutoVariable()@plt>
    0x2c1c5ba: lea    rdi,[rbx+0x150]
    0x2c1c5c1: call   1f07ed0 <FAutoVariable<Data::VariantMap, GameCore::Unit::IInstance>::~FAutoVariable()@plt>
    0x2c1c5c6: lea    rdi,[rbx+0x138]
    0x2c1c5cd: call   1ec58f0 <FAutoVariable<GameCore::PlayerTypes, GameCore::Unit::IInstance>::~FAutoVariable()@plt>
    0x2c1c5d2: lea    rdi,[rbx+0x120]
    0x2c1c5d9: call   1ec58f0 <FAutoVariable<GameCore::PlayerTypes, GameCore::Unit::IInstance>::~FAutoVariable()@plt>
    0x2c1c5de: lea    rdi,[rbx+0x108]
    0x2c1c5e5: call   1f071c0 <FAutoVariable<GameCore::DirectionTypes, GameCore::Unit::IInstance>::~FAutoVariable()@plt>
    0x2c1c5ea: lea    rdi,[rbx+0xf0]
    0x2c1c5f1: call   1e140c0 <FAutoVariable<GameCore::PlotCoord, GameCore::Unit::IInstance>::~FAutoVariable()@plt>
    0x2c1c5f6: lea    rdi,[rbx+0xd8]
    0x2c1c5fd: call   1f839e0 <FAutoVariable<GameCore::UnitAITypes, GameCore::Unit::IInstance>::~FAutoVariable()@plt>
    0x2c1c602: lea    rdi,[rbx+0xc0]
    0x2c1c609: call   1f1f820 <FAutoVariable<GameCore::UnitTypes, GameCore::Unit::IInstance>::~FAutoVariable()@plt>
    0x2c1c60e: lea    rdi,[rbx+0xa8]
    0x2c1c615: call   1efa0e0 <FAutoVariable<unsigned int, GameCore::Unit::IInstance>::~FAutoVariable()@plt>
    0x2c1c61a: lea    rdi,[rbx+0x8]
    0x2c1c61e: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2c1c623: mov    rdi,rbx
    0x2c1c626: pop    rbx
    0x2c1c627: jmp    1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    */
    /* XP2 assembly
    0x2c1c630: ud2
    */
    xp2::unimplemented(0x2c1c590);
}

// XP2 pending 0x2c1c760
bool IInstance::IsAI() const {
    /* XP2 assembly
    0x2c1c760: push   rbx
    0x2c1c761: mov    rbx,rdi
    0x2c1c764: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2c1c769: mov    esi,DWORD PTR [rbx+0x130]
    0x2c1c76f: mov    rdi,rax
    0x2c1c772: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2c1c777: mov    rdi,rax
    0x2c1c77a: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2c1c77f: xor    al,0x1
    0x2c1c781: pop    rbx
    0x2c1c782: ret
    */
    xp2::unimplemented(0x2c1c760);
}

} // namespace xp2::GameCore::Unit
