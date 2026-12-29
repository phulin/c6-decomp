#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x21a6dc0
template<class T>
Signals::CollectorFirstValid<T>::CollectorFirstValid() = default;

// Linux XP2 RVA 0x21a6dd0
template<class T>
auto Signals::CollectorFirstValid<T>::Result() -> const CollectorResult& { return m_result; }

// Linux XP2 RVA 0x21a6e50
template<class T>
bool Signals::CollectorFirstValid<T>::operator()(T res) {
    if (!m_result.IsValid() && res.IsValid()) m_result = res;
    return true;
}

// The implicit destructor releases the ::Types::Vector member.
// Linux XP2 RVA 0x2027460
// Linux XP2 RVA 0x2027340
template<class T>
Signals::CollectorVector<T>::CollectorVector() = default;

// Linux XP2 RVA 0x2027350
template<class T>
auto Signals::CollectorVector<T>::Result() -> const CollectorResult& { return m_result; }

// Linux XP2 RVA 0x2027470
template<class T>
bool Signals::CollectorVector<T>::operator()(T res) {
    m_result.push_back(res.begin(), res.size());
    return true;
}

} // namespace GameCore::Player
