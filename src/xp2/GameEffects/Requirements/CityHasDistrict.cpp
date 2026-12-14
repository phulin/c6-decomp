#include "xp2/GameEffects/Requirements/CityHasDistrict.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b0340
const char * CityHasDistrict::GetTypeName() {
    /* XP2 assembly
    0x23b0340: lea    rax,[rip+0xa63bce]        # 2e13f15 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2465>
    0x23b0347: ret
    */
    xp2::unimplemented(0x23b0340);
}

// XP2 pending 0x23b0350
void CityHasDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b0350: push   r14
    0x23b0352: push   rbx
    0x23b0353: push   rax
    0x23b0354: mov    rbx,rdi
    0x23b0357: lea    rsi,[rip+0xaef397]        # 2e9f6f5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9fc5>
    0x23b035e: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23b0363: mov    rdi,rbx
    0x23b0366: call   1e761a0 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::ICityInterface>()@plt>
    0x23b036b: lea    rsi,[rip+0xb80816]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x23b0372: mov    rdi,rbx
    0x23b0375: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23b037a: lea    rsi,[rip+0xaef3b1]        # 2e9f732 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa002>
    0x23b0381: mov    rdi,rax
    0x23b0384: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23b0389: lea    rsi,[rip+0xae834d]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x23b0390: mov    rdi,rax
    0x23b0393: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23b0398: lea    rsi,[rip+0xaeb44b]        # 2e9b7ea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x60ba>
    0x23b039f: mov    rdi,rax
    0x23b03a2: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23b03a7: mov    rdi,rax
    0x23b03aa: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23b03af: lea    rsi,[rip+0xaef3a3]        # 2e9f759 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa029>
    0x23b03b6: mov    rdi,rbx
    0x23b03b9: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23b03be: lea    rsi,[rip+0xaef39f]        # 2e9f764 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa034>
    0x23b03c5: mov    rdi,rax
    0x23b03c8: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23b03cd: lea    r14,[rip+0xae7c0f]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23b03d4: mov    rdi,rax
    0x23b03d7: mov    rsi,r14
    0x23b03da: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23b03df: lea    rsi,[rip+0xae8d0a]        # 2e990f0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39c0>
    0x23b03e6: mov    rdi,rax
    0x23b03e9: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23b03ee: lea    rsi,[rip+0xaef3ca]        # 2e9f7bf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa08f>
    0x23b03f5: mov    rdi,rbx
    0x23b03f8: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23b03fd: lea    rsi,[rip+0xaef3cd]        # 2e9f7d1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa0a1>
    0x23b0404: mov    rdi,rax
    0x23b0407: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23b040c: mov    rdi,rax
    0x23b040f: mov    rsi,r14
    0x23b0412: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23b0417: lea    rsi,[rip+0xaecb1c]        # 2e9cf3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x780a>
    0x23b041e: mov    rdi,rax
    0x23b0421: add    rsp,0x8
    0x23b0425: pop    rbx
    0x23b0426: pop    r14
    0x23b0428: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    xp2::unimplemented(0x23b0350);
}

// XP2 pending 0x23b0720
// XP2 pending 0x23b07f0
CityHasDistrict::~CityHasDistrict() {
    /* XP2 assembly
    0x23b0720: push   r15
    0x23b0722: push   r14
    0x23b0724: push   r13
    0x23b0726: push   r12
    0x23b0728: push   rbx
    0x23b0729: mov    r13,rdi
    0x23b072c: mov    rax,QWORD PTR [rip+0x175fd6d]        # 3b104a0 <vtable for GameEffects::Requirements::CityHasDistrict+0xdeaf0>
    0x23b0733: add    rax,0x10
    0x23b0737: mov    QWORD PTR [r13+0x0],rax
    0x23b073b: lea    r14,[r13+0x90]
    0x23b0742: mov    rdi,r14
    0x23b0745: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b074a: lea    r15,[r13+0xa0]
    0x23b0751: mov    rdi,r15
    0x23b0754: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b0759: lea    r12,[r13+0xb0]
    0x23b0760: mov    rdi,r12
    0x23b0763: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b0768: lea    rbx,[r13+0xc0]
    0x23b076f: mov    rdi,rbx
    0x23b0772: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b0777: mov    rdi,rbx
    0x23b077a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b077f: mov    rdi,r12
    0x23b0782: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b0787: mov    rdi,r15
    0x23b078a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b078f: mov    rdi,r14
    0x23b0792: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b0797: mov    rdi,r13
    0x23b079a: pop    rbx
    0x23b079b: pop    r12
    0x23b079d: pop    r13
    0x23b079f: pop    r14
    0x23b07a1: pop    r15
    0x23b07a3: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b07a8: mov    rbx,rax
    0x23b07ab: lea    rdi,[r13+0xc0]
    0x23b07b2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b07b7: lea    rdi,[r13+0xb0]
    0x23b07be: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b07c3: lea    rdi,[r13+0xa0]
    0x23b07ca: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b07cf: mov    rdi,r14
    0x23b07d2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b07d7: mov    rdi,r13
    0x23b07da: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b07df: mov    rdi,rbx
    0x23b07e2: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b07f0: push   rbx
    0x23b07f1: mov    rbx,rdi
    0x23b07f4: call   1e19f00 <GameEffects::Requirements::CityHasDistrict::~CityHasDistrict()@plt>
    0x23b07f9: mov    rdi,rbx
    0x23b07fc: pop    rbx
    0x23b07fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b0720);
}

} // namespace xp2::GameEffects::Requirements
