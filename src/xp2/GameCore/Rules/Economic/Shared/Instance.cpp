#include "xp2/GameCore/Rules/Economic/Shared/Instance.hpp"

namespace xp2::GameCore::Rules::Economic::Shared {

// XP2 pending 0x26ad940
unsigned int Instance::GetUnitCostGroup(GameCore::UnitTypes eUnit) {
    /* XP2 assembly
    0x26ad940: push   rbx
    0x26ad941: sub    rsp,0x20
    0x26ad945: mov    ebx,edi
    0x26ad947: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26ad94c: mov    rdi,rax
    0x26ad94f: mov    esi,ebx
    0x26ad951: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x26ad956: mov    esi,0x49a686f6
    0x26ad95b: mov    rdi,rax
    0x26ad95e: call   1ed4230 <GameCore::Definition::IProperties::FindProperty(unsigned int) const@plt>
    0x26ad963: test   rax,rax
    0x26ad966: je     26ad9b9
    0x26ad968: mov    rdi,rax
    0x26ad96b: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x26ad970: mov    rbx,rax
    0x26ad973: xorps  xmm0,xmm0
    0x26ad976: movaps XMMWORD PTR [rsp],xmm0
    0x26ad97a: mov    QWORD PTR [rsp+0x10],0x0
    0x26ad983: mov    rdi,rbx
    0x26ad986: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x26ad98b: mov    rdi,rsp
    0x26ad98e: mov    rsi,rbx
    0x26ad991: mov    rdx,rax
    0x26ad994: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x26ad999: test   BYTE PTR [rsp],0x1
    0x26ad99d: lea    rdi,[rsp+0x1]
    0x26ad9a2: cmovne rdi,QWORD PTR [rsp+0x10]
    0x26ad9a8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26ad9ad: mov    ebx,eax
    0x26ad9af: mov    rdi,rsp
    0x26ad9b2: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x26ad9b7: jmp    26ad9bb
    0x26ad9b9: xor    ebx,ebx
    0x26ad9bb: mov    eax,ebx
    0x26ad9bd: add    rsp,0x20
    0x26ad9c1: pop    rbx
    0x26ad9c2: ret
    0x26ad9c3: mov    rbx,rax
    0x26ad9c6: mov    rdi,rsp
    0x26ad9c9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x26ad9ce: mov    rdi,rbx
    0x26ad9d1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26ad940);
}

// XP2 pending 0x26ad9e0
unsigned int Instance::GetBuildingCostGroup(GameCore::BuildingTypes eBuilding) {
    /* XP2 assembly
    0x26ad9e0: push   rbx
    0x26ad9e1: sub    rsp,0x20
    0x26ad9e5: mov    ebx,edi
    0x26ad9e7: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x26ad9ec: mov    rdi,rax
    0x26ad9ef: mov    esi,ebx
    0x26ad9f1: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x26ad9f6: mov    esi,0x49a686f6
    0x26ad9fb: mov    rdi,rax
    0x26ad9fe: call   1ed4230 <GameCore::Definition::IProperties::FindProperty(unsigned int) const@plt>
    0x26ada03: test   rax,rax
    0x26ada06: je     26ada59
    0x26ada08: mov    rdi,rax
    0x26ada0b: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x26ada10: mov    rbx,rax
    0x26ada13: xorps  xmm0,xmm0
    0x26ada16: movaps XMMWORD PTR [rsp],xmm0
    0x26ada1a: mov    QWORD PTR [rsp+0x10],0x0
    0x26ada23: mov    rdi,rbx
    0x26ada26: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x26ada2b: mov    rdi,rsp
    0x26ada2e: mov    rsi,rbx
    0x26ada31: mov    rdx,rax
    0x26ada34: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x26ada39: test   BYTE PTR [rsp],0x1
    0x26ada3d: lea    rdi,[rsp+0x1]
    0x26ada42: cmovne rdi,QWORD PTR [rsp+0x10]
    0x26ada48: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26ada4d: mov    ebx,eax
    0x26ada4f: mov    rdi,rsp
    0x26ada52: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x26ada57: jmp    26ada5b
    0x26ada59: xor    ebx,ebx
    0x26ada5b: mov    eax,ebx
    0x26ada5d: add    rsp,0x20
    0x26ada61: pop    rbx
    0x26ada62: ret
    0x26ada63: mov    rbx,rax
    0x26ada66: mov    rdi,rsp
    0x26ada69: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x26ada6e: mov    rdi,rbx
    0x26ada71: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26ad9e0);
}

// XP2 pending 0x26ada80
unsigned int Instance::GetDistrictCostGroup(GameCore::DistrictTypes eDistrict) {
    /* XP2 assembly
    0x26ada80: push   rbx
    0x26ada81: sub    rsp,0x20
    0x26ada85: mov    ebx,edi
    0x26ada87: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x26ada8c: mov    rdi,rax
    0x26ada8f: mov    esi,ebx
    0x26ada91: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x26ada96: mov    esi,0x49a686f6
    0x26ada9b: mov    rdi,rax
    0x26ada9e: call   1ed4230 <GameCore::Definition::IProperties::FindProperty(unsigned int) const@plt>
    0x26adaa3: test   rax,rax
    0x26adaa6: je     26adaf9
    0x26adaa8: mov    rdi,rax
    0x26adaab: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x26adab0: mov    rbx,rax
    0x26adab3: xorps  xmm0,xmm0
    0x26adab6: movaps XMMWORD PTR [rsp],xmm0
    0x26adaba: mov    QWORD PTR [rsp+0x10],0x0
    0x26adac3: mov    rdi,rbx
    0x26adac6: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x26adacb: mov    rdi,rsp
    0x26adace: mov    rsi,rbx
    0x26adad1: mov    rdx,rax
    0x26adad4: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x26adad9: test   BYTE PTR [rsp],0x1
    0x26adadd: lea    rdi,[rsp+0x1]
    0x26adae2: cmovne rdi,QWORD PTR [rsp+0x10]
    0x26adae8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26adaed: mov    ebx,eax
    0x26adaef: mov    rdi,rsp
    0x26adaf2: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x26adaf7: jmp    26adafb
    0x26adaf9: xor    ebx,ebx
    0x26adafb: mov    eax,ebx
    0x26adafd: add    rsp,0x20
    0x26adb01: pop    rbx
    0x26adb02: ret
    0x26adb03: mov    rbx,rax
    0x26adb06: mov    rdi,rsp
    0x26adb09: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x26adb0e: mov    rdi,rbx
    0x26adb11: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26ada80);
}

} // namespace xp2::GameCore::Rules::Economic::Shared
