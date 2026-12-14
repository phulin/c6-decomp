#include "GameCore/Exports/FeatureLayout.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c85b10
void FeatureLayout::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c85b20
void* FeatureLayout::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c85b30
FeatureLayout::FeatureLayout(GameCore::Map::FeatureLayout * pkFeatureLayout)
    : m_pkFeatureLayout(pkFeatureLayout), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c85b60
FeatureLayout::~FeatureLayout() = default;

// Linux XP2 RVA 0x2c85b70
void * FeatureLayout::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IFeatureLayout1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IFeatureLayout1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c85bd0
void FeatureLayout::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c85be0
const uint16_t * FeatureLayout::GetPlots() const {
    /* XP2 assembly
    0x2c85be0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c85be4: test   rdi,rdi
    0x2c85be7: je     2c85bf8
    0x2c85be9: push   rax
    0x2c85bea: call   1f9d2b0 <GameCore::Map::FeatureLayout::GetPlots() const@plt>
    0x2c85bef: mov    rdi,rax
    0x2c85bf2: pop    rax
    0x2c85bf3: jmp    1e651a0 <eastl::vector<unsigned short, eastl::allocator>::data() const@plt>
    0x2c85bf8: xor    eax,eax
    0x2c85bfa: ret
    */
    xp2::unimplemented(0x2c85be0);
}

// XP2 pending 0x2c85c00
unsigned int FeatureLayout::GetPlotCount() const {
    /* XP2 assembly
    0x2c85c00: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c85c04: test   rdi,rdi
    0x2c85c07: je     2c85c18
    0x2c85c09: push   rax
    0x2c85c0a: call   1f9d2b0 <GameCore::Map::FeatureLayout::GetPlots() const@plt>
    0x2c85c0f: mov    rdi,rax
    0x2c85c12: pop    rax
    0x2c85c13: jmp    1e67300 <eastl::vector<unsigned short, eastl::allocator>::size() const@plt>
    0x2c85c18: xor    eax,eax
    0x2c85c1a: ret
    */
    xp2::unimplemented(0x2c85c00);
}

// XP2 pending 0x2c85c20
unsigned int FeatureLayout::GetLowestPlotIndex() const {
    /* XP2 assembly
    0x2c85c20: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c85c24: test   rdi,rdi
    0x2c85c27: je     2c85c2e
    0x2c85c29: jmp    1e45200 <GameCore::Map::FeatureLayout::GetLowestPlotIndex() const@plt>
    0x2c85c2e: mov    eax,0xffffffff
    0x2c85c33: ret
    */
    xp2::unimplemented(0x2c85c20);
}

// Linux XP2 RVA 0x2c85c80
unsigned int FeatureLayout::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c85c90
unsigned int FeatureLayout::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
