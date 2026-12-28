#pragma once
#include "GameCore/Shared/GameSummaryRepository.hpp"
#include "GameCore/Shared/GameSummaryRepository.inl"
namespace GameCore::Shared {
inline uint GameSummaryRepository::GetMomentCount() const {
    return unsigned(m_Moments.size());
}
}
namespace GameCore::Shared {
inline uint GameSummaryRepository::AddDataSet(const char * szName, const char * szLocName, const char * szLocDescription, bool visible, GameCore::Shared::GameSummaryRepository::CollectionType dataCollectionType) {
    if (!szName || !*szName) return 0;
    std::string name(szName);
    std::string locName(szLocName);
    std::string locDescription(szLocDescription);
    return AddDataSet(name, locName, locDescription, visible, dataCollectionType);
}
}
