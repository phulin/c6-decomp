#include "xp2/GameCore/Unit/RockBand.hpp"

namespace xp2::GameCore::Unit {

// XP2 pending 0x2c2d2e0
GameCore::Unit::RockBand & RockBand::operator=(const GameCore::Unit::RockBand &) {
    /* XP2 assembly
    0x2c2d2e0: push   r14
    0x2c2d2e2: push   rbx
    0x2c2d2e3: push   rax
    0x2c2d2e4: mov    rbx,rsi
    0x2c2d2e7: mov    r14,rdi
    0x2c2d2ea: call   1fb0b50 <GameCore::ParentPtr<GameCore::Unit::Instance>::operator=(GameCore::ParentPtr<GameCore::Unit::Instance> const&)@plt>
    0x2c2d2ef: movups xmm0,XMMWORD PTR [rbx+0x8]
    0x2c2d2f3: movups xmm1,XMMWORD PTR [rbx+0x18]
    0x2c2d2f7: movups xmm2,XMMWORD PTR [rbx+0x28]
    0x2c2d2fb: movups XMMWORD PTR [r14+0x8],xmm0
    0x2c2d300: movups XMMWORD PTR [r14+0x18],xmm1
    0x2c2d305: movups XMMWORD PTR [r14+0x28],xmm2
    0x2c2d30a: lea    rdi,[r14+0x38]
    0x2c2d30e: lea    rsi,[rbx+0x38]
    0x2c2d312: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2c2d317: lea    rdi,[r14+0x50]
    0x2c2d31b: lea    rsi,[rbx+0x50]
    0x2c2d31f: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2c2d324: lea    rdi,[r14+0x68]
    0x2c2d328: lea    rsi,[rbx+0x68]
    0x2c2d32c: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2c2d331: mov    rdi,r14
    0x2c2d334: sub    rdi,0xffffffffffffff80
    0x2c2d338: mov    rsi,rbx
    0x2c2d33b: sub    rsi,0xffffffffffffff80
    0x2c2d33f: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2c2d344: lea    rdi,[r14+0x98]
    0x2c2d34b: lea    rsi,[rbx+0x98]
    0x2c2d352: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2c2d357: lea    rdi,[r14+0xb0]
    0x2c2d35e: add    rbx,0xb0
    0x2c2d365: mov    rsi,rbx
    0x2c2d368: call   1f989f0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> const&)@plt>
    0x2c2d36d: mov    rax,r14
    0x2c2d370: add    rsp,0x8
    0x2c2d374: pop    rbx
    0x2c2d375: pop    r14
    0x2c2d377: ret
    */
    xp2::unimplemented(0x2c2d2e0);
}

// XP2 pending 0x2c3d4b0
RockBand::~RockBand() {
    /* XP2 assembly
    0x2c3d4b0: push   rbx
    0x2c3d4b1: mov    rbx,rdi
    0x2c3d4b4: lea    rdi,[rbx+0xb0]
    0x2c3d4bb: call   1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x2c3d4c0: lea    rdi,[rbx+0x98]
    0x2c3d4c7: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2c3d4cc: mov    rdi,rbx
    0x2c3d4cf: sub    rdi,0xffffffffffffff80
    0x2c3d4d3: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2c3d4d8: lea    rdi,[rbx+0x68]
    0x2c3d4dc: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2c3d4e1: lea    rdi,[rbx+0x50]
    0x2c3d4e5: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2c3d4ea: lea    rdi,[rbx+0x38]
    0x2c3d4ee: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2c3d4f3: mov    rdi,rbx
    0x2c3d4f6: pop    rbx
    0x2c3d4f7: jmp    1f88790 <GameCore::ParentPtr<GameCore::Unit::Instance>::~ParentPtr()@plt>
    */
    xp2::unimplemented(0x2c3d4b0);
}

// XP2 pending 0x2c3d510
GameCore::Unit::RockBand & RockBand::operator=(GameCore::Unit::RockBand &&) {
    /* XP2 assembly
    0x2c3d510: push   r14
    0x2c3d512: push   rbx
    0x2c3d513: push   rax
    0x2c3d514: mov    rbx,rsi
    0x2c3d517: mov    r14,rdi
    0x2c3d51a: call   1fb0b50 <GameCore::ParentPtr<GameCore::Unit::Instance>::operator=(GameCore::ParentPtr<GameCore::Unit::Instance> const&)@plt>
    0x2c3d51f: movups xmm0,XMMWORD PTR [rbx+0x8]
    0x2c3d523: movups xmm1,XMMWORD PTR [rbx+0x18]
    0x2c3d527: movups xmm2,XMMWORD PTR [rbx+0x28]
    0x2c3d52b: movups XMMWORD PTR [r14+0x8],xmm0
    0x2c3d530: movups XMMWORD PTR [r14+0x18],xmm1
    0x2c3d535: movups XMMWORD PTR [r14+0x28],xmm2
    0x2c3d53a: lea    rdi,[r14+0x38]
    0x2c3d53e: lea    rsi,[rbx+0x38]
    0x2c3d542: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2c3d547: lea    rdi,[r14+0x50]
    0x2c3d54b: lea    rsi,[rbx+0x50]
    0x2c3d54f: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2c3d554: lea    rdi,[r14+0x68]
    0x2c3d558: lea    rsi,[rbx+0x68]
    0x2c3d55c: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2c3d561: mov    rdi,r14
    0x2c3d564: sub    rdi,0xffffffffffffff80
    0x2c3d568: mov    rsi,rbx
    0x2c3d56b: sub    rsi,0xffffffffffffff80
    0x2c3d56f: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2c3d574: lea    rdi,[r14+0x98]
    0x2c3d57b: lea    rsi,[rbx+0x98]
    0x2c3d582: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2c3d587: lea    rdi,[r14+0xb0]
    0x2c3d58e: add    rbx,0xb0
    0x2c3d595: mov    rsi,rbx
    0x2c3d598: call   1ee6210 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>&&)@plt>
    0x2c3d59d: mov    rax,r14
    0x2c3d5a0: add    rsp,0x8
    0x2c3d5a4: pop    rbx
    0x2c3d5a5: pop    r14
    0x2c3d5a7: ret
    */
    xp2::unimplemented(0x2c3d510);
}

// XP2 pending 0x2c454e0
xp2::Type<"AutoVariableString"> RockBand::toString() const {
    /* XP2 assembly
    0x2c454e0: push   rbp
    0x2c454e1: push   r15
    0x2c454e3: push   r14
    0x2c454e5: push   r13
    0x2c454e7: push   r12
    0x2c454e9: push   rbx
    0x2c454ea: push   rax
    0x2c454eb: mov    rbx,rsi
    0x2c454ee: mov    r14,rdi
    0x2c454f1: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c454f6: mov    esi,0x200
    0x2c454fb: mov    rdi,r14
    0x2c454fe: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c45503: mov    edx,DWORD PTR [rbx+0xc]
    0x2c45506: mov    ecx,DWORD PTR [rbx+0x10]
    0x2c45509: mov    r8d,DWORD PTR [rbx+0x14]
    0x2c4550d: mov    r9d,DWORD PTR [rbx+0x18]
    0x2c45511: mov    r10d,DWORD PTR [rbx+0x1c]
    0x2c45515: mov    r11d,DWORD PTR [rbx+0x20]
    0x2c45519: mov    r15d,DWORD PTR [rbx+0x24]
    0x2c4551d: mov    r12d,DWORD PTR [rbx+0x28]
    0x2c45521: mov    r13d,DWORD PTR [rbx+0x2c]
    0x2c45525: mov    ebp,DWORD PTR [rbx+0x30]
    0x2c45528: mov    ebx,DWORD PTR [rbx+0x34]
    0x2c4552b: sub    rsp,0x8
    0x2c4552f: lea    rsi,[rip+0x32df8f]        # 2f734c5 <typeinfo name for GameCore::Unit::RockBand::GetActivationPlots(Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >&, int) const::$_0+0x95>
    0x2c45536: mov    eax,0x0
    0x2c4553b: mov    rdi,r14
    0x2c4553e: push   rbx
    0x2c4553f: push   rbp
    0x2c45540: push   r13
    0x2c45542: push   r12
    0x2c45544: push   r15
    0x2c45546: push   r11
    0x2c45548: push   r10
    0x2c4554a: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c4554f: add    rsp,0x40
    0x2c45553: mov    rax,r14
    0x2c45556: add    rsp,0x8
    0x2c4555a: pop    rbx
    0x2c4555b: pop    r12
    0x2c4555d: pop    r13
    0x2c4555f: pop    r14
    0x2c45561: pop    r15
    0x2c45563: pop    rbp
    0x2c45564: ret
    0x2c45565: mov    rbx,rax
    0x2c45568: mov    rdi,r14
    0x2c4556b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c45570: mov    rdi,rbx
    0x2c45573: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c454e0);
}

} // namespace xp2::GameCore::Unit
