#include "GameCore/Definition/MapTemperature.hpp"

namespace GameCore::Definition {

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

// Linux XP2 RVA 0x223e8d0
MapTemperature::MapTemperature() = default;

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

// Linux XP2 RVA 0x227de30
// Linux XP2 RVA 0x227de70
MapTemperature::~MapTemperature() = default;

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

} // namespace GameCore::Definition
