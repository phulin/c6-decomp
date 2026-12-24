#pragma once

#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Optional.inl"
#include "String/Base.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2c4f1e0
inline const char * Resolution::GetEarliestEra() const {
    return m_EarliestEra.IsValid() ? m_EarliestEra.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2c4f210
inline uint32 Resolution::GetEarliestEraHash() const {
    return m_EarliestEraHash;
}

// Linux XP2 RVA 0x2c4f220
inline const char * Resolution::GetLatestEra() const {
    return m_LatestEra.IsValid() ? m_LatestEra.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2c4f250
inline uint32 Resolution::GetLatestEraHash() const {
    return m_LatestEraHash;
}

} // namespace GameCore::Definition
