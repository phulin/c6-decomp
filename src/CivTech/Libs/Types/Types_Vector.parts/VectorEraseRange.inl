#pragma once

#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"

namespace Types {

// Linux XP2 RVA 0x2833040
template<class T, class A>
T* Vector<T, A>::erase(T* first, T* last) {
    if (last >= first && first >= m_kBlock.pBlock && last <= m_kBlock.pBlock + m_nCurrSize) {
        const unsigned count = static_cast<unsigned>(last - first);
        T* const limit = m_kBlock.pBlock + m_nCurrSize;
        for (T* src = last; src < limit; ++src) *first++ = std::move(*src);
        m_nCurrSize -= count;
        Destroy(m_kBlock.pBlock + m_nCurrSize, count);
        // XP2 returns the original past-the-range iterator.
        return last;
    }
    return end();
}

} // namespace Types
