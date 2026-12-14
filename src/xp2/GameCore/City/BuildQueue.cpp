#include "xp2/GameCore/City/BuildQueue.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x285ce10
void BuildQueue::RestoreVisualState() {
    /* XP2 assembly
    0x285ce10: ret
    */
    xp2::unimplemented(0x285ce10);
}

// XP2 pending 0x285ce20
void BuildQueue::RestoreVisibility() {
    /* XP2 assembly
    0x285ce20: ret
    */
    xp2::unimplemented(0x285ce20);
}

// XP2 pending 0x285ce30
xp2::Type<"AutoVariableString"> BuildQueue::toString() const {
    /* XP2 assembly
    0x285ce30: push   rbp
    0x285ce31: push   r15
    0x285ce33: push   r14
    0x285ce35: push   r13
    0x285ce37: push   r12
    0x285ce39: push   rbx
    0x285ce3a: sub    rsp,0x28
    0x285ce3e: mov    r14,rsi
    0x285ce41: mov    rbx,rdi
    0x285ce44: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x285ce49: mov    esi,0x200
    0x285ce4e: mov    rdi,rbx
    0x285ce51: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x285ce56: mov    r15d,DWORD PTR [r14+0x1f0]
    0x285ce5d: lea    rdi,[r14+0x310]
    0x285ce64: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x285ce69: mov    r12d,eax
    0x285ce6c: lea    rdi,[r14+0x30c]
    0x285ce73: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x285ce78: mov    r13d,eax
    0x285ce7b: lea    rdi,[r14+0x1f4]
    0x285ce82: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x285ce87: mov    ebp,eax
    0x285ce89: lea    rsi,[rip+0x6c3eb3]        # 2f20d43 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x7d3>
    0x285ce90: xor    eax,eax
    0x285ce92: mov    rdi,rbx
    0x285ce95: mov    edx,r15d
    0x285ce98: mov    ecx,r12d
    0x285ce9b: mov    r8d,r13d
    0x285ce9e: mov    r9d,ebp
    0x285cea1: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x285cea6: lea    rsi,[rip+0x6c3f0c]        # 2f20db9 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x849>
    0x285cead: mov    rdi,rbx
    0x285ceb0: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285ceb5: lea    rdi,[r14+0x314]
    0x285cebc: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x285cec1: mov    DWORD PTR [rsp+0x8],eax
    0x285cec5: lea    rsi,[rsp+0x8]
    0x285ceca: mov    rdi,rbx
    0x285cecd: call   1ef3e00 <operator<<(AutoVariableString&, int const&)@plt>
    0x285ced2: lea    rsi,[rip+0x6c3f02]        # 2f20ddb <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x86b>
    0x285ced9: mov    rdi,rbx
    0x285cedc: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285cee1: lea    rdi,[r14+0x318]
    0x285cee8: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x285ceed: mov    DWORD PTR [rsp+0x8],eax
    0x285cef1: lea    rsi,[rsp+0x8]
    0x285cef6: mov    rdi,rbx
    0x285cef9: call   1ef3e00 <operator<<(AutoVariableString&, int const&)@plt>
    0x285cefe: lea    rsi,[rip+0x6c3f00]        # 2f20e05 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x895>
    0x285cf05: mov    rdi,rbx
    0x285cf08: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285cf0d: lea    rdi,[r14+0x31c]
    0x285cf14: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x285cf19: mov    DWORD PTR [rsp+0x8],eax
    0x285cf1d: lea    rsi,[rsp+0x8]
    0x285cf22: mov    rdi,rbx
    0x285cf25: call   1ef3e00 <operator<<(AutoVariableString&, int const&)@plt>
    0x285cf2a: lea    rsi,[rip+0x6c3ef7]        # 2f20e28 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x8b8>
    0x285cf31: mov    rdi,rbx
    0x285cf34: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285cf39: lea    rdi,[r14+0x320]
    0x285cf40: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x285cf45: mov    DWORD PTR [rsp+0x8],eax
    0x285cf49: lea    rsi,[rsp+0x8]
    0x285cf4e: mov    rdi,rbx
    0x285cf51: call   1ef3e00 <operator<<(AutoVariableString&, int const&)@plt>
    0x285cf56: lea    rsi,[rip+0x6c3eec]        # 2f20e49 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x8d9>
    0x285cf5d: mov    rdi,rbx
    0x285cf60: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285cf65: lea    rdi,[r14+0x324]
    0x285cf6c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x285cf71: mov    DWORD PTR [rsp+0x8],eax
    0x285cf75: lea    rsi,[rsp+0x8]
    0x285cf7a: mov    rdi,rbx
    0x285cf7d: call   1ef3e00 <operator<<(AutoVariableString&, int const&)@plt>
    0x285cf82: lea    rsi,[rip+0x6c3ef4]        # 2f20e7d <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x90d>
    0x285cf89: mov    rdi,rbx
    0x285cf8c: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285cf91: lea    rdi,[r14+0x328]
    0x285cf98: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x285cf9d: mov    DWORD PTR [rsp+0x8],eax
    0x285cfa1: lea    rsi,[rsp+0x8]
    0x285cfa6: mov    rdi,rbx
    0x285cfa9: call   1ef3e00 <operator<<(AutoVariableString&, int const&)@plt>
    0x285cfae: lea    rsi,[rip+0x6c3efc]        # 2f20eb1 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x941>
    0x285cfb5: mov    rdi,rbx
    0x285cfb8: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285cfbd: lea    rsi,[r14+0x390]
    0x285cfc4: mov    rdi,rbx
    0x285cfc7: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285cfcc: lea    rsi,[rip+0x6c3ef5]        # 2f20ec8 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x958>
    0x285cfd3: mov    rdi,rbx
    0x285cfd6: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285cfdb: lea    rsi,[r14+0x3ad]
    0x285cfe2: mov    rdi,rbx
    0x285cfe5: call   1f8c1b0 <operator<<(AutoVariableString&, bool const&)@plt>
    0x285cfea: lea    rsi,[rip+0x6c3f00]        # 2f20ef1 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x981>
    0x285cff1: mov    rdi,rbx
    0x285cff4: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285cff9: lea    rdi,[r14+0x3b0]
    0x285d000: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x285d005: mov    DWORD PTR [rsp+0x8],eax
    0x285d009: lea    rsi,[rsp+0x8]
    0x285d00e: mov    rdi,rbx
    0x285d011: call   1ef3e00 <operator<<(AutoVariableString&, int const&)@plt>
    0x285d016: lea    rsi,[rip+0x6c3efe]        # 2f20f1b <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x9ab>
    0x285d01d: mov    rdi,rbx
    0x285d020: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d025: lea    rsi,[r14+0x308]
    0x285d02c: mov    rdi,rbx
    0x285d02f: call   1e51ec0 <operator<<(AutoVariableString&, FixedPointT<8u> const&)@plt>
    0x285d034: lea    rsi,[rip+0x6c3f01]        # 2f20f3c <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x9cc>
    0x285d03b: mov    rdi,rbx
    0x285d03e: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d043: lea    rsi,[r14+0x218]
    0x285d04a: mov    rdi,rbx
    0x285d04d: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d052: lea    rsi,[rip+0x6c3efb]        # 2f20f54 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x9e4>
    0x285d059: mov    rdi,rbx
    0x285d05c: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d061: lea    rsi,[r14+0x290]
    0x285d068: mov    rdi,rbx
    0x285d06b: call   1e38c30 <AutoVariableString& operator<< <short, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d070: lea    rsi,[rip+0x6c3ef5]        # 2f20f6c <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x9fc>
    0x285d077: mov    rdi,rbx
    0x285d07a: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d07f: lea    rsi,[r14+0x230]
    0x285d086: mov    rdi,rbx
    0x285d089: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d08e: lea    rsi,[rip+0x6c3eeb]        # 2f20f80 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xa10>
    0x285d095: mov    rdi,rbx
    0x285d098: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d09d: lea    rsi,[r14+0x248]
    0x285d0a4: mov    rdi,rbx
    0x285d0a7: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d0ac: lea    rsi,[rip+0x6c3ee5]        # 2f20f98 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xa28>
    0x285d0b3: mov    rdi,rbx
    0x285d0b6: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d0bb: lea    rsi,[r14+0x260]
    0x285d0c2: mov    rdi,rbx
    0x285d0c5: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d0ca: lea    rsi,[rip+0x6c3ede]        # 2f20faf <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xa3f>
    0x285d0d1: mov    rdi,rbx
    0x285d0d4: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d0d9: lea    rsi,[r14+0x278]
    0x285d0e0: mov    rdi,rbx
    0x285d0e3: call   1e38c30 <AutoVariableString& operator<< <short, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d0e8: lea    rsi,[rip+0x6c3ed2]        # 2f20fc1 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xa51>
    0x285d0ef: mov    rdi,rbx
    0x285d0f2: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d0f7: lea    rsi,[r14+0x2a8]
    0x285d0fe: mov    rdi,rbx
    0x285d101: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d106: lea    rsi,[rip+0x6c3ed8]        # 2f20fe5 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xa75>
    0x285d10d: mov    rdi,rbx
    0x285d110: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d115: lea    rsi,[r14+0x2c0]
    0x285d11c: mov    rdi,rbx
    0x285d11f: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d124: lea    rsi,[rip+0x6c3eda]        # 2f21005 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xa95>
    0x285d12b: mov    rdi,rbx
    0x285d12e: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d133: lea    rsi,[r14+0x2d8]
    0x285d13a: mov    rdi,rbx
    0x285d13d: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d142: lea    rsi,[rip+0x6c3ee0]        # 2f21029 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xab9>
    0x285d149: mov    rdi,rbx
    0x285d14c: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d151: lea    rsi,[r14+0x2f0]
    0x285d158: mov    rdi,rbx
    0x285d15b: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d160: lea    rsi,[rip+0x6c3ee5]        # 2f2104c <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xadc>
    0x285d167: mov    rdi,rbx
    0x285d16a: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d16f: lea    rsi,[r14+0x360]
    0x285d176: mov    rdi,rbx
    0x285d179: call   1e26ee0 <AutoVariableString& operator<< <int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d17e: lea    rsi,[rip+0x6c3edc]        # 2f21061 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xaf1>
    0x285d185: mov    rdi,rbx
    0x285d188: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d18d: lea    rsi,[r14+0x330]
    0x285d194: mov    rdi,rbx
    0x285d197: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d19c: lea    rsi,[rip+0x6c3ef5]        # 2f21098 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xb28>
    0x285d1a3: mov    rdi,rbx
    0x285d1a6: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d1ab: lea    rsi,[r14+0x348]
    0x285d1b2: mov    rdi,rbx
    0x285d1b5: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d1ba: lea    rsi,[rip+0x6c3f0c]        # 2f210cd <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xb5d>
    0x285d1c1: mov    rdi,rbx
    0x285d1c4: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d1c9: lea    rsi,[r14+0x200]
    0x285d1d0: mov    rdi,rbx
    0x285d1d3: call   1e039b0 <AutoVariableString& operator<< <bool, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d1d8: lea    rsi,[rip+0x6c3f0a]        # 2f210e9 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xb79>
    0x285d1df: mov    rdi,rbx
    0x285d1e2: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d1e7: lea    rsi,[r14+0x378]
    0x285d1ee: mov    rdi,rbx
    0x285d1f1: call   1e439f0 <AutoVariableString& operator<< <GameCore::City::FeatureOverride, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::City::FeatureOverride, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d1f6: lea    rsi,[rip+0x6c3f03]        # 2f21100 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xb90>
    0x285d1fd: mov    rdi,rbx
    0x285d200: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d205: lea    rsi,[r14+0x3a8]
    0x285d20c: mov    rdi,rbx
    0x285d20f: call   1e40710 <operator<<(AutoVariableString&, unsigned int const&)@plt>
    0x285d214: lea    rsi,[rip+0x6c3f06]        # 2f21121 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xbb1>
    0x285d21b: mov    rdi,rbx
    0x285d21e: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d223: lea    rdi,[rsp+0x8]
    0x285d228: mov    rsi,r14
    0x285d22b: call   1f352f0 <GameCore::City::BuildQueueType::toString() const@plt>
    0x285d230: lea    rsi,[rsp+0x8]
    0x285d235: mov    rdi,rbx
    0x285d238: call   1ef1860 <eastl::basic_string<char, eastl::allocator>::operator+=(eastl::basic_string<char, eastl::allocator> const&)@plt>
    0x285d23d: lea    rdi,[rsp+0x8]
    0x285d242: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x285d247: mov    rax,rbx
    0x285d24a: add    rsp,0x28
    0x285d24e: pop    rbx
    0x285d24f: pop    r12
    0x285d251: pop    r13
    0x285d253: pop    r14
    0x285d255: pop    r15
    0x285d257: pop    rbp
    0x285d258: ret
    0x285d259: mov    r14,rax
    0x285d25c: lea    rdi,[rsp+0x8]
    0x285d261: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x285d266: jmp    285d27b
    0x285d268: jmp    285d278
    0x285d26a: jmp    285d278
    0x285d26c: jmp    285d278
    0x285d26e: jmp    285d278
    0x285d270: jmp    285d278
    0x285d272: jmp    285d278
    0x285d274: jmp    285d278
    0x285d276: jmp    285d278
    0x285d278: mov    r14,rax
    0x285d27b: mov    rdi,rbx
    0x285d27e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x285d283: mov    rdi,r14
    0x285d286: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x285ce30);
}

// XP2 pending 0x285d290
unsigned int BuildQueue::GetConstructionLocationListSize() const {
    /* XP2 assembly
    0x285d290: add    rdi,0x290
    0x285d297: jmp    1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x285d290);
}

// XP2 pending 0x285d2a0
unsigned int BuildQueue::GetConstructionLocationList(short * pkBuffer, unsigned int uiBufferSize) const {
    /* XP2 assembly
    0x285d2a0: push   rbp
    0x285d2a1: push   r14
    0x285d2a3: push   rbx
    0x285d2a4: mov    ebp,edx
    0x285d2a6: mov    r14,rsi
    0x285d2a9: mov    rbx,rdi
    0x285d2ac: add    rbx,0x290
    0x285d2b3: mov    rdi,rbx
    0x285d2b6: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d2bb: test   r14,r14
    0x285d2be: je     285d2ec
    0x285d2c0: cmp    eax,ebp
    0x285d2c2: ja     285d2ce
    0x285d2c4: mov    rdi,rbx
    0x285d2c7: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d2cc: mov    ebp,eax
    0x285d2ce: test   ebp,ebp
    0x285d2d0: je     285d2f0
    0x285d2d2: mov    rdi,rbx
    0x285d2d5: call   1eee6f0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x285d2da: mov    edx,ebp
    0x285d2dc: add    rdx,rdx
    0x285d2df: mov    rdi,r14
    0x285d2e2: mov    rsi,rax
    0x285d2e5: call   1e25e30 <memcpy@plt>
    0x285d2ea: jmp    285d2f2
    0x285d2ec: mov    ebp,eax
    0x285d2ee: jmp    285d2f2
    0x285d2f0: xor    ebp,ebp
    0x285d2f2: mov    eax,ebp
    0x285d2f4: pop    rbx
    0x285d2f5: pop    r14
    0x285d2f7: pop    rbp
    0x285d2f8: ret
    */
    xp2::unimplemented(0x285d2a0);
}

// XP2 pending 0x285d300
unsigned int BuildQueue::GetUnitListSize() const {
    /* XP2 assembly
    0x285d300: add    rdi,0x230
    0x285d307: jmp    1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x285d300);
}

// XP2 pending 0x285d310
void BuildQueue::GetUnitsProgress(int * pkBuffer, unsigned int uiBufferSize) const {
    /* XP2 assembly
    0x285d310: push   rbp
    0x285d311: push   r15
    0x285d313: push   r14
    0x285d315: push   r12
    0x285d317: push   rbx
    0x285d318: mov    r14d,edx
    0x285d31b: mov    rbx,rsi
    0x285d31e: mov    r15,rdi
    0x285d321: test   rbx,rbx
    0x285d324: je     285d362
    0x285d326: test   r14d,r14d
    0x285d329: je     285d362
    0x285d32b: lea    r12,[r15+0x230]
    0x285d332: xor    ebp,ebp
    0x285d334: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x285d340: mov    rdi,r12
    0x285d343: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d348: cmp    ebp,eax
    0x285d34a: jae    285d362
    0x285d34c: mov    rdi,r15
    0x285d34f: mov    esi,ebp
    0x285d351: call   1e98480 <GameCore::City::BuildQueue::GetProgress(GameCore::UnitTypes) const@plt>
    0x285d356: mov    DWORD PTR [rbx+rbp*4],eax
    0x285d359: add    rbp,0x1
    0x285d35d: cmp    ebp,r14d
    0x285d360: jb     285d340
    0x285d362: pop    rbx
    0x285d363: pop    r12
    0x285d365: pop    r14
    0x285d367: pop    r15
    0x285d369: pop    rbp
    0x285d36a: ret
    */
    xp2::unimplemented(0x285d310);
}

// XP2 pending 0x285d370
void BuildQueue::GetUnitsCost(int * pkBuffer, unsigned int uiBufferSize) const {
    /* XP2 assembly
    0x285d370: push   rbp
    0x285d371: push   r15
    0x285d373: push   r14
    0x285d375: push   r12
    0x285d377: push   rbx
    0x285d378: mov    r14d,edx
    0x285d37b: mov    rbx,rsi
    0x285d37e: mov    r15,rdi
    0x285d381: test   rbx,rbx
    0x285d384: je     285d3c4
    0x285d386: test   r14d,r14d
    0x285d389: je     285d3c4
    0x285d38b: lea    r12,[r15+0x230]
    0x285d392: xor    ebp,ebp
    0x285d394: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x285d3a0: mov    rdi,r12
    0x285d3a3: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d3a8: cmp    ebp,eax
    0x285d3aa: jae    285d3c4
    0x285d3ac: xor    edx,edx
    0x285d3ae: mov    rdi,r15
    0x285d3b1: mov    esi,ebp
    0x285d3b3: call   1f8f450 <GameCore::City::BuildQueue::GetUnitProductionCost(GameCore::UnitTypes, GameCore::MilitaryFormationTypes) const@plt>
    0x285d3b8: mov    DWORD PTR [rbx+rbp*4],eax
    0x285d3bb: add    rbp,0x1
    0x285d3bf: cmp    ebp,r14d
    0x285d3c2: jb     285d3a0
    0x285d3c4: pop    rbx
    0x285d3c5: pop    r12
    0x285d3c7: pop    r14
    0x285d3c9: pop    r15
    0x285d3cb: pop    rbp
    0x285d3cc: ret
    */
    xp2::unimplemented(0x285d370);
}

// XP2 pending 0x285d3d0
void BuildQueue::GetUnitsCorpsCost(int * pkBuffer, unsigned int uiBufferSize) const {
    /* XP2 assembly
    0x285d3d0: push   rbp
    0x285d3d1: push   r15
    0x285d3d3: push   r14
    0x285d3d5: push   r12
    0x285d3d7: push   rbx
    0x285d3d8: mov    r14d,edx
    0x285d3db: mov    rbx,rsi
    0x285d3de: mov    r15,rdi
    0x285d3e1: test   rbx,rbx
    0x285d3e4: je     285d422
    0x285d3e6: test   r14d,r14d
    0x285d3e9: je     285d422
    0x285d3eb: lea    r12,[r15+0x230]
    0x285d3f2: xor    ebp,ebp
    0x285d3f4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x285d400: mov    rdi,r12
    0x285d403: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d408: cmp    ebp,eax
    0x285d40a: jae    285d422
    0x285d40c: mov    rdi,r15
    0x285d40f: mov    esi,ebp
    0x285d411: call   1f2c2b0 <GameCore::City::BuildQueue::GetUnitCorpsProductionCost(GameCore::UnitTypes) const@plt>
    0x285d416: mov    DWORD PTR [rbx+rbp*4],eax
    0x285d419: add    rbp,0x1
    0x285d41d: cmp    ebp,r14d
    0x285d420: jb     285d400
    0x285d422: pop    rbx
    0x285d423: pop    r12
    0x285d425: pop    r14
    0x285d427: pop    r15
    0x285d429: pop    rbp
    0x285d42a: ret
    */
    xp2::unimplemented(0x285d3d0);
}

// XP2 pending 0x285d430
void BuildQueue::GetUnitsArmyCost(int * pkBuffer, unsigned int uiBufferSize) const {
    /* XP2 assembly
    0x285d430: push   rbp
    0x285d431: push   r15
    0x285d433: push   r14
    0x285d435: push   r12
    0x285d437: push   rbx
    0x285d438: mov    r14d,edx
    0x285d43b: mov    rbx,rsi
    0x285d43e: mov    r15,rdi
    0x285d441: test   rbx,rbx
    0x285d444: je     285d482
    0x285d446: test   r14d,r14d
    0x285d449: je     285d482
    0x285d44b: lea    r12,[r15+0x230]
    0x285d452: xor    ebp,ebp
    0x285d454: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x285d460: mov    rdi,r12
    0x285d463: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d468: cmp    ebp,eax
    0x285d46a: jae    285d482
    0x285d46c: mov    rdi,r15
    0x285d46f: mov    esi,ebp
    0x285d471: call   1f4bd80 <GameCore::City::BuildQueue::GetUnitArmyProductionCost(GameCore::UnitTypes) const@plt>
    0x285d476: mov    DWORD PTR [rbx+rbp*4],eax
    0x285d479: add    rbp,0x1
    0x285d47d: cmp    ebp,r14d
    0x285d480: jb     285d460
    0x285d482: pop    rbx
    0x285d483: pop    r12
    0x285d485: pop    r14
    0x285d487: pop    r15
    0x285d489: pop    rbp
    0x285d48a: ret
    */
    xp2::unimplemented(0x285d430);
}

// XP2 pending 0x285d490
void BuildQueue::GetUnitsResourceCost(int * pkBuffer, unsigned int uiBufferSize) const {
    /* XP2 assembly
    0x285d490: push   rbp
    0x285d491: push   r15
    0x285d493: push   r14
    0x285d495: push   r12
    0x285d497: push   rbx
    0x285d498: mov    r14d,edx
    0x285d49b: mov    r15,rsi
    0x285d49e: mov    r12,rdi
    0x285d4a1: test   r15,r15
    0x285d4a4: je     285d505
    0x285d4a6: mov    rdi,r12
    0x285d4a9: call   1e0ee10 <GameCore::City::BuildQueue::GetCity() const@plt>
    0x285d4ae: mov    rdi,rax
    0x285d4b1: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x285d4b6: mov    edi,eax
    0x285d4b8: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x285d4bd: mov    rdi,rax
    0x285d4c0: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x285d4c5: test   r14d,r14d
    0x285d4c8: je     285d505
    0x285d4ca: lea    rbx,[r12+0x230]
    0x285d4d2: xor    ebp,ebp
    0x285d4d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x285d4e0: mov    rdi,rbx
    0x285d4e3: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d4e8: cmp    ebp,eax
    0x285d4ea: jae    285d505
    0x285d4ec: xor    edx,edx
    0x285d4ee: mov    rdi,r12
    0x285d4f1: mov    esi,ebp
    0x285d4f3: call   1e09480 <GameCore::City::BuildQueue::GetUnitResourceCost(GameCore::UnitTypes, GameCore::MilitaryFormationTypes) const@plt>
    0x285d4f8: mov    DWORD PTR [r15+rbp*4],eax
    0x285d4fc: add    rbp,0x1
    0x285d500: cmp    ebp,r14d
    0x285d503: jb     285d4e0
    0x285d505: pop    rbx
    0x285d506: pop    r12
    0x285d508: pop    r14
    0x285d50a: pop    r15
    0x285d50c: pop    rbp
    0x285d50d: ret
    */
    xp2::unimplemented(0x285d490);
}

// XP2 pending 0x285d510
void BuildQueue::GetUnitsCorpsResourceCost(int * pkBuffer, unsigned int uiBufferSize) const {
    /* XP2 assembly
    0x285d510: push   rbp
    0x285d511: push   r15
    0x285d513: push   r14
    0x285d515: push   r12
    0x285d517: push   rbx
    0x285d518: mov    r14d,edx
    0x285d51b: mov    r15,rsi
    0x285d51e: mov    r12,rdi
    0x285d521: test   r15,r15
    0x285d524: je     285d588
    0x285d526: mov    rdi,r12
    0x285d529: call   1e0ee10 <GameCore::City::BuildQueue::GetCity() const@plt>
    0x285d52e: mov    rdi,rax
    0x285d531: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x285d536: mov    edi,eax
    0x285d538: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x285d53d: mov    rdi,rax
    0x285d540: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x285d545: test   r14d,r14d
    0x285d548: je     285d588
    0x285d54a: lea    rbx,[r12+0x230]
    0x285d552: xor    ebp,ebp
    0x285d554: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x285d560: mov    rdi,rbx
    0x285d563: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d568: cmp    ebp,eax
    0x285d56a: jae    285d588
    0x285d56c: mov    edx,0x1
    0x285d571: mov    rdi,r12
    0x285d574: mov    esi,ebp
    0x285d576: call   1e09480 <GameCore::City::BuildQueue::GetUnitResourceCost(GameCore::UnitTypes, GameCore::MilitaryFormationTypes) const@plt>
    0x285d57b: mov    DWORD PTR [r15+rbp*4],eax
    0x285d57f: add    rbp,0x1
    0x285d583: cmp    ebp,r14d
    0x285d586: jb     285d560
    0x285d588: pop    rbx
    0x285d589: pop    r12
    0x285d58b: pop    r14
    0x285d58d: pop    r15
    0x285d58f: pop    rbp
    0x285d590: ret
    */
    xp2::unimplemented(0x285d510);
}

// XP2 pending 0x285d5a0
void BuildQueue::GetUnitsArmyResourceCost(int * pkBuffer, unsigned int uiBufferSize) const {
    /* XP2 assembly
    0x285d5a0: push   rbp
    0x285d5a1: push   r15
    0x285d5a3: push   r14
    0x285d5a5: push   r12
    0x285d5a7: push   rbx
    0x285d5a8: mov    r14d,edx
    0x285d5ab: mov    r15,rsi
    0x285d5ae: mov    r12,rdi
    0x285d5b1: test   r15,r15
    0x285d5b4: je     285d618
    0x285d5b6: mov    rdi,r12
    0x285d5b9: call   1e0ee10 <GameCore::City::BuildQueue::GetCity() const@plt>
    0x285d5be: mov    rdi,rax
    0x285d5c1: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x285d5c6: mov    edi,eax
    0x285d5c8: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x285d5cd: mov    rdi,rax
    0x285d5d0: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x285d5d5: test   r14d,r14d
    0x285d5d8: je     285d618
    0x285d5da: lea    rbx,[r12+0x230]
    0x285d5e2: xor    ebp,ebp
    0x285d5e4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x285d5f0: mov    rdi,rbx
    0x285d5f3: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d5f8: cmp    ebp,eax
    0x285d5fa: jae    285d618
    0x285d5fc: mov    edx,0x2
    0x285d601: mov    rdi,r12
    0x285d604: mov    esi,ebp
    0x285d606: call   1e09480 <GameCore::City::BuildQueue::GetUnitResourceCost(GameCore::UnitTypes, GameCore::MilitaryFormationTypes) const@plt>
    0x285d60b: mov    DWORD PTR [r15+rbp*4],eax
    0x285d60f: add    rbp,0x1
    0x285d613: cmp    ebp,r14d
    0x285d616: jb     285d5f0
    0x285d618: pop    rbx
    0x285d619: pop    r12
    0x285d61b: pop    r14
    0x285d61d: pop    r15
    0x285d61f: pop    rbp
    0x285d620: ret
    */
    xp2::unimplemented(0x285d5a0);
}

// XP2 pending 0x285d630
unsigned int BuildQueue::GetBuildingListSize() const {
    /* XP2 assembly
    0x285d630: add    rdi,0x218
    0x285d637: jmp    1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x285d630);
}

// XP2 pending 0x285d640
void BuildQueue::GetBuildingsProgress(int * pkBuffer, unsigned int uiBufferSize) const {
    /* XP2 assembly
    0x285d640: push   rbp
    0x285d641: push   r15
    0x285d643: push   r14
    0x285d645: push   r12
    0x285d647: push   rbx
    0x285d648: mov    r14d,edx
    0x285d64b: mov    rbx,rsi
    0x285d64e: mov    r15,rdi
    0x285d651: test   rbx,rbx
    0x285d654: je     285d692
    0x285d656: test   r14d,r14d
    0x285d659: je     285d692
    0x285d65b: lea    r12,[r15+0x218]
    0x285d662: xor    ebp,ebp
    0x285d664: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x285d670: mov    rdi,r12
    0x285d673: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d678: cmp    ebp,eax
    0x285d67a: jae    285d692
    0x285d67c: mov    rdi,r15
    0x285d67f: mov    esi,ebp
    0x285d681: call   1ec2b10 <GameCore::City::BuildQueue::GetProgress(GameCore::BuildingTypes) const@plt>
    0x285d686: mov    DWORD PTR [rbx+rbp*4],eax
    0x285d689: add    rbp,0x1
    0x285d68d: cmp    ebp,r14d
    0x285d690: jb     285d670
    0x285d692: pop    rbx
    0x285d693: pop    r12
    0x285d695: pop    r14
    0x285d697: pop    r15
    0x285d699: pop    rbp
    0x285d69a: ret
    */
    xp2::unimplemented(0x285d640);
}

// XP2 pending 0x285d6a0
void BuildQueue::GetBuildingsCost(int * pkBuffer, unsigned int uiBufferSize) const {
    /* XP2 assembly
    0x285d6a0: push   rbp
    0x285d6a1: push   r15
    0x285d6a3: push   r14
    0x285d6a5: push   r12
    0x285d6a7: push   rbx
    0x285d6a8: mov    r14d,edx
    0x285d6ab: mov    rbx,rsi
    0x285d6ae: mov    r15,rdi
    0x285d6b1: test   rbx,rbx
    0x285d6b4: je     285d6f7
    0x285d6b6: test   r14d,r14d
    0x285d6b9: je     285d6f7
    0x285d6bb: lea    r12,[r15+0x218]
    0x285d6c2: xor    ebp,ebp
    0x285d6c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x285d6d0: mov    rdi,r12
    0x285d6d3: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d6d8: cmp    ebp,eax
    0x285d6da: jae    285d6f7
    0x285d6dc: mov    edx,0xffffffff
    0x285d6e1: mov    rdi,r15
    0x285d6e4: mov    esi,ebp
    0x285d6e6: call   1f0c740 <GameCore::City::BuildQueue::GetBuildingProductionCost(GameCore::BuildingTypes, GameCore::FeatureTypes, GameCore::ResourceTypes) const@plt>
    0x285d6eb: mov    DWORD PTR [rbx+rbp*4],eax
    0x285d6ee: add    rbp,0x1
    0x285d6f2: cmp    ebp,r14d
    0x285d6f5: jb     285d6d0
    0x285d6f7: pop    rbx
    0x285d6f8: pop    r12
    0x285d6fa: pop    r14
    0x285d6fc: pop    r15
    0x285d6fe: pop    rbp
    0x285d6ff: ret
    */
    xp2::unimplemented(0x285d6a0);
}

// XP2 pending 0x285d700
unsigned int BuildQueue::GetDistrictListSize() const {
    /* XP2 assembly
    0x285d700: add    rdi,0x248
    0x285d707: jmp    1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x285d700);
}

// XP2 pending 0x285d710
void BuildQueue::GetDistrictsProgress(int * pkBuffer, unsigned int uiBufferSize) const {
    /* XP2 assembly
    0x285d710: push   rbp
    0x285d711: push   r15
    0x285d713: push   r14
    0x285d715: push   r12
    0x285d717: push   rbx
    0x285d718: mov    r14d,edx
    0x285d71b: mov    rbx,rsi
    0x285d71e: mov    r15,rdi
    0x285d721: test   rbx,rbx
    0x285d724: je     285d762
    0x285d726: test   r14d,r14d
    0x285d729: je     285d762
    0x285d72b: lea    r12,[r15+0x248]
    0x285d732: xor    ebp,ebp
    0x285d734: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x285d740: mov    rdi,r12
    0x285d743: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d748: cmp    ebp,eax
    0x285d74a: jae    285d762
    0x285d74c: mov    rdi,r15
    0x285d74f: mov    esi,ebp
    0x285d751: call   1e80870 <GameCore::City::BuildQueue::GetProgress(GameCore::DistrictTypes) const@plt>
    0x285d756: mov    DWORD PTR [rbx+rbp*4],eax
    0x285d759: add    rbp,0x1
    0x285d75d: cmp    ebp,r14d
    0x285d760: jb     285d740
    0x285d762: pop    rbx
    0x285d763: pop    r12
    0x285d765: pop    r14
    0x285d767: pop    r15
    0x285d769: pop    rbp
    0x285d76a: ret
    */
    xp2::unimplemented(0x285d710);
}

// XP2 pending 0x285d770
void BuildQueue::GetDistrictsCost(int * pkBuffer, unsigned int uiBufferSize) const {
    /* XP2 assembly
    0x285d770: push   rbp
    0x285d771: push   r15
    0x285d773: push   r14
    0x285d775: push   r12
    0x285d777: push   rbx
    0x285d778: mov    r14d,edx
    0x285d77b: mov    rbx,rsi
    0x285d77e: mov    r15,rdi
    0x285d781: test   rbx,rbx
    0x285d784: je     285d7c7
    0x285d786: test   r14d,r14d
    0x285d789: je     285d7c7
    0x285d78b: lea    r12,[r15+0x248]
    0x285d792: xor    ebp,ebp
    0x285d794: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x285d7a0: mov    rdi,r12
    0x285d7a3: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d7a8: cmp    ebp,eax
    0x285d7aa: jae    285d7c7
    0x285d7ac: mov    edx,0xffffffff
    0x285d7b1: mov    rdi,r15
    0x285d7b4: mov    esi,ebp
    0x285d7b6: call   1e84030 <GameCore::City::BuildQueue::GetDistrictProductionCost(GameCore::DistrictTypes, GameCore::FeatureTypes, GameCore::ResourceTypes) const@plt>
    0x285d7bb: mov    DWORD PTR [rbx+rbp*4],eax
    0x285d7be: add    rbp,0x1
    0x285d7c2: cmp    ebp,r14d
    0x285d7c5: jb     285d7a0
    0x285d7c7: pop    rbx
    0x285d7c8: pop    r12
    0x285d7ca: pop    r14
    0x285d7cc: pop    r15
    0x285d7ce: pop    rbp
    0x285d7cf: ret
    */
    xp2::unimplemented(0x285d770);
}

// XP2 pending 0x285d7d0
unsigned int BuildQueue::GetProjectListSize() const {
    /* XP2 assembly
    0x285d7d0: add    rdi,0x260
    0x285d7d7: jmp    1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x285d7d0);
}

// XP2 pending 0x285d7e0
void BuildQueue::GetProjectsProgress(int * pkBuffer, unsigned int uiBufferSize) const {
    /* XP2 assembly
    0x285d7e0: push   rbp
    0x285d7e1: push   r15
    0x285d7e3: push   r14
    0x285d7e5: push   r12
    0x285d7e7: push   rbx
    0x285d7e8: mov    r14d,edx
    0x285d7eb: mov    rbx,rsi
    0x285d7ee: mov    r15,rdi
    0x285d7f1: test   rbx,rbx
    0x285d7f4: je     285d832
    0x285d7f6: test   r14d,r14d
    0x285d7f9: je     285d832
    0x285d7fb: lea    r12,[r15+0x260]
    0x285d802: xor    ebp,ebp
    0x285d804: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x285d810: mov    rdi,r12
    0x285d813: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d818: cmp    ebp,eax
    0x285d81a: jae    285d832
    0x285d81c: mov    rdi,r15
    0x285d81f: mov    esi,ebp
    0x285d821: call   1f1b860 <GameCore::City::BuildQueue::GetProgress(GameCore::ProjectTypes) const@plt>
    0x285d826: mov    DWORD PTR [rbx+rbp*4],eax
    0x285d829: add    rbp,0x1
    0x285d82d: cmp    ebp,r14d
    0x285d830: jb     285d810
    0x285d832: pop    rbx
    0x285d833: pop    r12
    0x285d835: pop    r14
    0x285d837: pop    r15
    0x285d839: pop    rbp
    0x285d83a: ret
    */
    xp2::unimplemented(0x285d7e0);
}

// XP2 pending 0x285d840
void BuildQueue::GetProjectsCost(int * pkBuffer, unsigned int uiBufferSize) const {
    /* XP2 assembly
    0x285d840: push   rbp
    0x285d841: push   r15
    0x285d843: push   r14
    0x285d845: push   r12
    0x285d847: push   rbx
    0x285d848: mov    r14d,edx
    0x285d84b: mov    rbx,rsi
    0x285d84e: mov    r15,rdi
    0x285d851: test   rbx,rbx
    0x285d854: je     285d892
    0x285d856: test   r14d,r14d
    0x285d859: je     285d892
    0x285d85b: lea    r12,[r15+0x260]
    0x285d862: xor    ebp,ebp
    0x285d864: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x285d870: mov    rdi,r12
    0x285d873: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d878: cmp    ebp,eax
    0x285d87a: jae    285d892
    0x285d87c: mov    rdi,r15
    0x285d87f: mov    esi,ebp
    0x285d881: call   1e8bcb0 <GameCore::City::BuildQueue::GetProjectProductionCost(GameCore::ProjectTypes) const@plt>
    0x285d886: mov    DWORD PTR [rbx+rbp*4],eax
    0x285d889: add    rbp,0x1
    0x285d88d: cmp    ebp,r14d
    0x285d890: jb     285d870
    0x285d892: pop    rbx
    0x285d893: pop    r12
    0x285d895: pop    r14
    0x285d897: pop    r15
    0x285d899: pop    rbp
    0x285d89a: ret
    */
    xp2::unimplemented(0x285d840);
}

// XP2 pending 0x285f5d0
BuildQueue::ProgressUpdateParameters::~ProgressUpdateParameters() {
    /* XP2 assembly
    0x285f5d0: add    rdi,0x10
    0x285f5d4: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    xp2::unimplemented(0x285f5d0);
}

} // namespace xp2::GameCore::City
