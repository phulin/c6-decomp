#include "xp2/GameCore/Definition/MapTemperature.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22021f0
void MapTemperature::SetDescription(const char * description) {
    /* XP2 assembly
    0x22021f0: add    rdi,0x30
    0x22021f4: test   rsi,rsi
    0x22021f7: je     22021fe
    0x22021f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22021fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x22021f0);
}

// XP2 pending 0x2202210
void MapTemperature::SetMapTemperatureType(const char * mapTemperatureType) {
    /* XP2 assembly
    0x2202210: push   r14
    0x2202212: push   rbx
    0x2202213: push   rax
    0x2202214: mov    rbx,rsi
    0x2202217: mov    r14,rdi
    0x220221a: lea    rdi,[r14+0x38]
    0x220221e: test   rbx,rbx
    0x2202221: je     2202235
    0x2202223: mov    rsi,rbx
    0x2202226: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220222b: mov    rdi,rbx
    0x220222e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2202233: jmp    220223c
    0x2202235: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220223a: xor    eax,eax
    0x220223c: mov    DWORD PTR [r14+0x18],eax
    0x2202240: add    rsp,0x8
    0x2202244: pop    rbx
    0x2202245: pop    r14
    0x2202247: ret
    */
    xp2::unimplemented(0x2202210);
}

// XP2 pending 0x2202250
void MapTemperature::SetName(const char * name) {
    /* XP2 assembly
    0x2202250: add    rdi,0x40
    0x2202254: test   rsi,rsi
    0x2202257: je     220225e
    0x2202259: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220225e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2202250);
}

// XP2 pending 0x223e8d0
MapTemperature::MapTemperature() {
    /* XP2 assembly
    0x223e8d0: push   r15
    0x223e8d2: push   r14
    0x223e8d4: push   r12
    0x223e8d6: push   rbx
    0x223e8d7: push   rax
    0x223e8d8: mov    rbx,rdi
    0x223e8db: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223e8e0: mov    rax,QWORD PTR [rip+0x18dd5b1]        # 3b1be98 <vtable for GameCore::Definition::MapTemperature+0xf5f30>
    0x223e8e7: add    rax,0x10
    0x223e8eb: mov    QWORD PTR [rbx],rax
    0x223e8ee: lea    rdi,[rbx+0x1c]
    0x223e8f2: call   1f2af20 <GameCore::Optional<float>::Optional()@plt>
    0x223e8f7: lea    rdi,[rbx+0x24]
    0x223e8fb: call   1f2af20 <GameCore::Optional<float>::Optional()@plt>
    0x223e900: lea    r14,[rbx+0x30]
    0x223e904: mov    rdi,r14
    0x223e907: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e90c: lea    r12,[rbx+0x38]
    0x223e910: mov    rdi,r12
    0x223e913: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e918: lea    rdi,[rbx+0x40]
    0x223e91c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e921: add    rsp,0x8
    0x223e925: pop    rbx
    0x223e926: pop    r12
    0x223e928: pop    r14
    0x223e92a: pop    r15
    0x223e92c: ret
    0x223e92d: mov    r15,rax
    0x223e930: mov    rdi,r12
    0x223e933: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223e938: jmp    223e93d
    0x223e93a: mov    r15,rax
    0x223e93d: mov    rdi,r14
    0x223e940: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223e945: jmp    223e94a
    0x223e947: mov    r15,rax
    0x223e94a: mov    rdi,rbx
    0x223e94d: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223e952: mov    rdi,r15
    0x223e955: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x223e8d0);
}

// XP2 pending 0x223e960
void MapTemperature::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223e960: mov    DWORD PTR [rdi+0x10],esi
    0x223e963: ret
    */
    xp2::unimplemented(0x223e960);
}

// XP2 pending 0x223e970
void MapTemperature::SetAverageStartingTemperature(const xp2::Type<"GameCore::Optional<float>"> & averageStartingTemperature) {
    /* XP2 assembly
    0x223e970: add    rdi,0x1c
    0x223e974: jmp    1f11640 <GameCore::Optional<float>::operator=(GameCore::Optional<float> const&)@plt>
    */
    xp2::unimplemented(0x223e970);
}

// XP2 pending 0x223e980
void MapTemperature::SetScale(const xp2::Type<"GameCore::Optional<float>"> & scale) {
    /* XP2 assembly
    0x223e980: add    rdi,0x24
    0x223e984: jmp    1f11640 <GameCore::Optional<float>::operator=(GameCore::Optional<float> const&)@plt>
    */
    xp2::unimplemented(0x223e980);
}

// XP2 pending 0x227de30
// XP2 pending 0x227de70
MapTemperature::~MapTemperature() {
    /* XP2 assembly
    0x227de30: push   rbx
    0x227de31: mov    rbx,rdi
    0x227de34: mov    rax,QWORD PTR [rip+0x189e05d]        # 3b1be98 <vtable for GameCore::Definition::MapTemperature+0xf5f30>
    0x227de3b: add    rax,0x10
    0x227de3f: mov    QWORD PTR [rbx],rax
    0x227de42: lea    rdi,[rbx+0x40]
    0x227de46: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227de4b: lea    rdi,[rbx+0x38]
    0x227de4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227de54: lea    rdi,[rbx+0x30]
    0x227de58: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227de5d: mov    rdi,rbx
    0x227de60: pop    rbx
    0x227de61: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227de70: push   rbx
    0x227de71: mov    rbx,rdi
    0x227de74: call   1ebaff0 <GameCore::Definition::MapTemperature::~MapTemperature()@plt>
    0x227de79: mov    rdi,rbx
    0x227de7c: pop    rbx
    0x227de7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227de30);
}

// XP2 pending 0x22e5450
void MapTemperature::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22e5450: mov    DWORD PTR [rdi+0x14],esi
    0x22e5453: ret
    */
    xp2::unimplemented(0x22e5450);
}

// XP2 pending 0x22e5980
uint32_t MapTemperature::GetTypeHash() const {
    /* XP2 assembly
    0x22e5980: mov    eax,DWORD PTR [rdi+0x18]
    0x22e5983: ret
    */
    xp2::unimplemented(0x22e5980);
}

// XP2 pending 0x231cea0
void MapTemperature::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231cea0: push   r14
    0x231cea2: push   rbx
    0x231cea3: push   rax
    0x231cea4: mov    r14,rsi
    0x231cea7: mov    rbx,rdi
    0x231ceaa: call   1edbeb0 <GameCore::Definition::MapTemperature::GetTypeName() const@plt>
    0x231ceaf: mov    rdi,rbx
    0x231ceb2: mov    rsi,r14
    0x231ceb5: mov    rdx,rax
    0x231ceb8: add    rsp,0x8
    0x231cebc: pop    rbx
    0x231cebd: pop    r14
    0x231cebf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231cea0);
}

// XP2 pending 0x231ced0
const char * MapTemperature::GetTypeName() const {
    /* XP2 assembly
    0x231ced0: add    rdi,0x38
    0x231ced4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231ced0);
}

// XP2 pending 0x2973ec0
xp2::Type<"GameCore::Optional<float>"> MapTemperature::GetAverageStartingTemperature() const {
    /* XP2 assembly
    0x2973ec0: push   rbx
    0x2973ec1: mov    rbx,rdi
    0x2973ec4: add    rsi,0x1c
    0x2973ec8: call   1f27fd0 <GameCore::Optional<float>::Optional(GameCore::Optional<float> const&)@plt>
    0x2973ecd: mov    rax,rbx
    0x2973ed0: pop    rbx
    0x2973ed1: ret
    */
    xp2::unimplemented(0x2973ec0);
}

} // namespace xp2::GameCore::Definition
