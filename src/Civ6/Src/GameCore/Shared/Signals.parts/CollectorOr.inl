#pragma once

#include "Civ6/Src/GameCore/Shared/Signals.h"

namespace GameCore::Message {

// Linux XP2 RVA 0x2026e30
template<class TResult>
CollectorOr<TResult>::CollectorOr() : m_result(false) {}

// Linux XP2 RVA 0x2026e40
template<class TResult>
auto CollectorOr<TResult>::Result() -> CollectorResult {
    return m_result;
}

// Linux XP2 RVA 0x2026e70
template<class TResult>
TResult CollectorOr<TResult>::operator()(TResult r) {
    m_result = r || m_result;
    return true;
}

} // namespace GameCore::Message
