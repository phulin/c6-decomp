#include "GameCore/Map/SparsePlotData.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2dd8cd0
void SparsePlotData<PlotYieldList>::Initialize(int numEntries, const PlotYieldList& emptyData) {
    m_mapPlotToIndex.assign(static_cast<unsigned int>(numEntries), -1);
    m_emptyData = emptyData;
}

// Linux XP2 RVA 0x2dd8f10
PlotYieldList& SparsePlotData<PlotYieldList>::operator[](int index) {
    if (index < 0 || index >= static_cast<int>(m_mapPlotToIndex.size())) return m_emptyData;
    auto& slot = m_mapPlotToIndex[index];
    if (slot != -1) return m_plotData[slot];
    slot = static_cast<int>(m_plotData.size());
    m_plotData.push_back(m_emptyData);
    return m_plotData.back();
}

// Linux XP2 RVA 0x2dd91f0
const PlotYieldList& SparsePlotData<PlotYieldList>::operator[](int index) const {
    if (index < 0 || index >= static_cast<int>(m_mapPlotToIndex.size())) return m_emptyData;
    const auto slot = m_mapPlotToIndex[index];
    return slot == -1 ? m_emptyData : m_plotData[slot];
}

// Linux XP2 RVA 0x2ddab90
SparsePlotData<PlotYieldList>::SparsePlotData() = default;

// XP2 pending 0x2ddb7c0
void SparsePlotData<PlotYieldList>::Deserialize(Serialization::IStream & kLoadFrom, SparsePlotData<PlotYieldList> & kWriteTo) {
    /* XP2 assembly
    0x2ddb7c0: push   r14
    0x2ddb7c2: push   rbx
    0x2ddb7c3: push   rax
    0x2ddb7c4: mov    rbx,rsi
    0x2ddb7c7: mov    r14,rdi
    0x2ddb7ca: lea    rsi,[rsp+0x4]
    0x2ddb7cf: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2ddb7d4: lea    rsi,[rbx+0x30]
    0x2ddb7d8: mov    rdi,r14
    0x2ddb7db: call   1f58a10 <Serialization::IStream& Serialization::operator>><int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions>(Serialization::IStream&, GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>&)@plt>
    0x2ddb7e0: mov    rdi,r14
    0x2ddb7e3: mov    rsi,rbx
    0x2ddb7e6: call   1ec6c70 <Serialization::IStream& Serialization::operator>><int, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x2ddb7eb: add    rbx,0x18
    0x2ddb7ef: mov    rdi,r14
    0x2ddb7f2: mov    rsi,rbx
    0x2ddb7f5: call   1e1ad20 <Serialization::IStream& Serialization::operator>><GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x2ddb7fa: add    rsp,0x8
    0x2ddb7fe: pop    rbx
    0x2ddb7ff: pop    r14
    0x2ddb801: ret
    */
    xp2::unimplemented(0x2ddb7c0);
}

// Linux XP2 RVA 0x2ddba90
SparsePlotData<PlotYieldList>::~SparsePlotData() = default;

// XP2 pending 0x2ddbac0
void SparsePlotData<PlotYieldList>::Serialize(Serialization::OStream & kSaveTo, const SparsePlotData<PlotYieldList> & kReadFrom) {
    /* XP2 assembly
    0x2ddbac0: push   r14
    0x2ddbac2: push   rbx
    0x2ddbac3: push   rax
    0x2ddbac4: mov    rbx,rsi
    0x2ddbac7: mov    r14,rdi
    0x2ddbaca: mov    DWORD PTR [rsp+0x4],0x4
    0x2ddbad2: lea    rsi,[rsp+0x4]
    0x2ddbad7: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2ddbadc: lea    rsi,[rbx+0x30]
    0x2ddbae0: mov    rdi,r14
    0x2ddbae3: call   1f591a0 <Serialization::OStream& Serialization::operator<< <int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions>(Serialization::OStream&, GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> const&)@plt>
    0x2ddbae8: mov    rdi,r14
    0x2ddbaeb: mov    rsi,rbx
    0x2ddbaee: call   1f3c500 <Serialization::OStream& Serialization::operator<< <int, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2ddbaf3: add    rbx,0x18
    0x2ddbaf7: mov    rdi,r14
    0x2ddbafa: mov    rsi,rbx
    0x2ddbafd: call   1f87300 <Serialization::OStream& Serialization::operator<< <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2ddbb02: add    rsp,0x8
    0x2ddbb06: pop    rbx
    0x2ddbb07: pop    r14
    0x2ddbb09: ret
    */
    xp2::unimplemented(0x2ddbac0);
}

// Linux XP2 RVA 0x2ddbca0
AutoVariableString SparsePlotData<PlotYieldList>::toString() const {
    return {};
}

// Linux XP2 RVA 0x2ddbcb0
SparsePlotData<PlotYieldList>& SparsePlotData<PlotYieldList>::operator=(SparsePlotData&&) = default;

// Linux XP2 RVA 0x2de1f20
SparsePlotData<PlotYieldList>& SparsePlotData<PlotYieldList>::operator=(const SparsePlotData&) = default;

// Linux XP2 RVA 0x2dd8d50
void SparsePlotData<eastl::vector<int>>::Initialize(int numEntries, const eastl::vector<int>& emptyData) {
    m_mapPlotToIndex.assign(static_cast<unsigned int>(numEntries), -1);
    m_emptyData = emptyData;
}

// Linux XP2 RVA 0x2ddecd0
SparsePlotData<eastl::vector<int>>::SparsePlotData() = default;

// XP2 pending 0x2ddf900
void SparsePlotData<eastl::vector<int>>::Deserialize(Serialization::IStream & kLoadFrom, SparsePlotData<eastl::vector<int>> & kWriteTo) {
    /* XP2 assembly
    0x2ddf900: push   r14
    0x2ddf902: push   rbx
    0x2ddf903: push   rax
    0x2ddf904: mov    rbx,rsi
    0x2ddf907: mov    r14,rdi
    0x2ddf90a: lea    rsi,[rsp+0x4]
    0x2ddf90f: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2ddf914: lea    rsi,[rbx+0x30]
    0x2ddf918: mov    rdi,r14
    0x2ddf91b: call   1ea6ee0 <Serialization::IStream& Serialization::operator>><int>(Serialization::IStream&, eastl::vector<int, eastl::allocator>&)@plt>
    0x2ddf920: mov    rdi,r14
    0x2ddf923: mov    rsi,rbx
    0x2ddf926: call   1ec6c70 <Serialization::IStream& Serialization::operator>><int, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x2ddf92b: add    rbx,0x18
    0x2ddf92f: mov    rdi,r14
    0x2ddf932: mov    rsi,rbx
    0x2ddf935: call   1f7e0a0 <Serialization::IStream& Serialization::operator>><eastl::vector<int, eastl::allocator>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<eastl::vector<int, eastl::allocator>, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x2ddf93a: add    rsp,0x8
    0x2ddf93e: pop    rbx
    0x2ddf93f: pop    r14
    0x2ddf941: ret
    */
    xp2::unimplemented(0x2ddf900);
}

// Linux XP2 RVA 0x2ddfbd0
SparsePlotData<eastl::vector<int>>::~SparsePlotData() = default;

// XP2 pending 0x2ddfc00
void SparsePlotData<eastl::vector<int>>::Serialize(Serialization::OStream & kSaveTo, const SparsePlotData<eastl::vector<int>> & kReadFrom) {
    /* XP2 assembly
    0x2ddfc00: push   r14
    0x2ddfc02: push   rbx
    0x2ddfc03: push   rax
    0x2ddfc04: mov    rbx,rsi
    0x2ddfc07: mov    r14,rdi
    0x2ddfc0a: mov    DWORD PTR [rsp+0x4],0x4
    0x2ddfc12: lea    rsi,[rsp+0x4]
    0x2ddfc17: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2ddfc1c: lea    rsi,[rbx+0x30]
    0x2ddfc20: mov    rdi,r14
    0x2ddfc23: call   1f66240 <Serialization::OStream& Serialization::operator<< <int>(Serialization::OStream&, eastl::vector<int, eastl::allocator> const&)@plt>
    0x2ddfc28: mov    rdi,r14
    0x2ddfc2b: mov    rsi,rbx
    0x2ddfc2e: call   1f3c500 <Serialization::OStream& Serialization::operator<< <int, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2ddfc33: add    rbx,0x18
    0x2ddfc37: mov    rdi,r14
    0x2ddfc3a: mov    rsi,rbx
    0x2ddfc3d: call   1f60b70 <Serialization::OStream& Serialization::operator<< <eastl::vector<int, eastl::allocator>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<eastl::vector<int, eastl::allocator>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2ddfc42: add    rsp,0x8
    0x2ddfc46: pop    rbx
    0x2ddfc47: pop    r14
    0x2ddfc49: ret
    */
    xp2::unimplemented(0x2ddfc00);
}

// Linux XP2 RVA 0x2ddfde0
AutoVariableString SparsePlotData<eastl::vector<int>>::toString() const {
    return {};
}

// Linux XP2 RVA 0x2ddfdf0
SparsePlotData<eastl::vector<int>>& SparsePlotData<eastl::vector<int>>::operator=(SparsePlotData&&) = default;

// Linux XP2 RVA 0x2de27c0
SparsePlotData<eastl::vector<int>>& SparsePlotData<eastl::vector<int>>::operator=(const SparsePlotData&) = default;

// Linux XP2 RVA 0x2de9b50
void SparsePlotData<eastl::vector<int>>::Clear() {
    m_mapPlotToIndex.clear();
    m_plotData.clear();
}

// Linux XP2 RVA 0x2de9c50
unsigned int SparsePlotData<eastl::vector<int>>::Size() const {
    return static_cast<unsigned int>(m_mapPlotToIndex.size());
}

// Linux XP2 RVA 0x2de9c60
const eastl::vector<int>& SparsePlotData<eastl::vector<int>>::operator[](int index) const {
    if (index < 0 || index >= static_cast<int>(m_mapPlotToIndex.size())) return m_emptyData;
    const auto slot = m_mapPlotToIndex[index];
    return slot == -1 ? m_emptyData : m_plotData[slot];
}

// Linux XP2 RVA 0x2de9f70
bool SparsePlotData<eastl::vector<int>>::IsEmpty() const {
    return m_mapPlotToIndex.empty();
}

// Linux XP2 RVA 0x2de9f80
bool SparsePlotData<eastl::vector<int>>::IsAllocated(int index) const {
    return index >= 0 && index < static_cast<int>(m_mapPlotToIndex.size()) &&
           m_mapPlotToIndex[index] != -1;
}

// Linux XP2 RVA 0x2de9fc0
eastl::vector<int>& SparsePlotData<eastl::vector<int>>::operator[](int index) {
    if (index < 0 || index >= static_cast<int>(m_mapPlotToIndex.size())) return m_emptyData;
    auto& slot = m_mapPlotToIndex[index];
    if (slot != -1) return m_plotData[slot];
    slot = static_cast<int>(m_plotData.size());
    m_plotData.push_back(m_emptyData);
    return m_plotData.back();
}

} // namespace GameCore::Map
