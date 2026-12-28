#pragma once
#include "GameCore/Shared/GameSummaryRepository.hpp"
#include "GameCore/Shared/GameSummaryRepository.inl"
namespace GameCore::Shared {
inline uint GameSummaryRepository::GetMomentCount() const {
    return unsigned(m_Moments.size());
}
}
