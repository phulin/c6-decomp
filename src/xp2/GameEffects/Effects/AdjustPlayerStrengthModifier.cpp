#include "xp2/GameEffects/Effects/AdjustPlayerStrengthModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2350290
void AdjustPlayerStrengthModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2350290: ret
    */
    xp2::unimplemented(0x2350290);
}

// XP2 pending 0x2350940
void AdjustPlayerStrengthModifier::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2350940: push   rbx
    0x2350941: mov    rbx,rsi
    0x2350944: mov    esi,DWORD PTR [rdi+0x54]
    0x2350947: mov    rdi,rbx
    0x235094a: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x235094f: mov    rdi,rbx
    0x2350952: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2350957: lea    rdx,[rip+0xbb94d4]        # 2f09e32 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x122>
    0x235095e: mov    rdi,rbx
    0x2350961: mov    esi,eax
    0x2350963: pop    rbx
    0x2350964: jmp    1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    */
    xp2::unimplemented(0x2350940);
}

// XP2 pending 0x2350970
bool AdjustPlayerStrengthModifier::GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    /* XP2 assembly
    0x2350970: xor    eax,eax
    0x2350972: ret
    */
    xp2::unimplemented(0x2350970);
}

// XP2 pending 0x2350980
bool AdjustPlayerStrengthModifier::GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, xp2::Type<"std::__1::string"> & value) const {
    /* XP2 assembly
    0x2350980: xor    eax,eax
    0x2350982: ret
    */
    xp2::unimplemented(0x2350980);
}

// XP2 pending 0x24323a0
// XP2 pending 0x24323d0
AdjustPlayerStrengthModifier::~AdjustPlayerStrengthModifier() {
    /* XP2 assembly
    0x24323a0: push   rbx
    0x24323a1: mov    rbx,rdi
    0x24323a4: mov    rax,QWORD PTR [rip+0x16edbfd]        # 3b1ffa8 <vtable for GameEffects::Effects::AdjustPlayerStrengthModifier+0xe0630>
    0x24323ab: add    rax,0x10
    0x24323af: mov    QWORD PTR [rbx],rax
    0x24323b2: lea    rdi,[rbx+0x28]
    0x24323b6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x24323bb: add    rbx,0x10
    0x24323bf: mov    rdi,rbx
    0x24323c2: pop    rbx
    0x24323c3: jmp    1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    */
    /* XP2 assembly
    0x24323d0: push   rbx
    0x24323d1: mov    rbx,rdi
    0x24323d4: call   1f04960 <GameEffects::Effects::AdjustPlayerStrengthModifier::~AdjustPlayerStrengthModifier()@plt>
    0x24323d9: mov    rdi,rbx
    0x24323dc: pop    rbx
    0x24323dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24323a0);
}

// XP2 pending 0x249cfe0
AdjustPlayerStrengthModifier::AdjustPlayerStrengthModifier() {
    /* XP2 assembly
    0x249cfe0: push   rbx
    0x249cfe1: mov    rbx,rdi
    0x249cfe4: call   1efb440 <GameEffects::IModifierEffect::IModifierEffect()@plt>
    0x249cfe9: mov    rax,QWORD PTR [rip+0x1682fb8]        # 3b1ffa8 <vtable for GameEffects::Effects::AdjustPlayerStrengthModifier+0xe0630>
    0x249cff0: add    rax,0x10
    0x249cff4: mov    QWORD PTR [rbx],rax
    0x249cff7: xorps  xmm0,xmm0
    0x249cffa: movups XMMWORD PTR [rbx+0x20],xmm0
    0x249cffe: movups XMMWORD PTR [rbx+0x10],xmm0
    0x249d002: mov    QWORD PTR [rbx+0x30],0x0
    0x249d00a: lea    rdi,[rbx+0x48]
    0x249d00e: pop    rbx
    0x249d00f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x249cfe0);
}

} // namespace xp2::GameEffects::Effects
