#include "FixedPointT.inl"
#include "GameCore/Shared/GameSummaryRepository.hpp"

namespace GameCore::Shared {

// Linux XP2 RVA 0x2d3b3f0
GameSummaryRepository::Moment::Moment()
    : Turn(0), Type(MomentType::None), Player1(NoPlayer), Player2(NoPlayer),
      PlotIndex(NoPlot), Data1(-1), Data2(-1) {}

// Linux XP2 RVA 0x2d3b500
GameSummaryRepository::PlotState::PlotState()
    : TerrainType(NoType), FeatureType(NoType), ResourceType(NoType),
      ConstructionType(NoType), OwnerId(NoPlayer), Pillaged(false) {}

// Linux XP2 RVA 0x2d3b5c0
uint GameSummaryRepository::AddDataSet(const char * szName, const char * szLocName, const char * szLocDescription, bool visible, GameCore::Shared::GameSummaryRepository::CollectionType dataCollectionType) {
    if (!szName || !*szName) return 0;
    return AddDataSet(std::string(szName), szLocName, szLocDescription, visible, dataCollectionType);
}

// Linux XP2 RVA 0x2d3be80
uint GameSummaryRepository::GetDataSetCount() const {
    return unsigned(m_DataSets.size());
}

// Linux XP2 RVA 0x2d3bf00
bool GameSummaryRepository::ClearDataSets() {
    m_DataSets.clear();
    return m_DataSets.empty();
}

// Linux XP2 RVA 0x2d3bf30
const char * GameSummaryRepository::GetDataSetName(uint index) const {
    return index < m_DataSets.size() ? std::get<0>(m_DataSets[index]).c_str() : nullptr;
}

// Linux XP2 RVA 0x2d3c050
GameCore::Shared::GameSummaryRepository::DataSet GameSummaryRepository::GetDataSetValues(uint index) const {
    return index < m_DataSets.size() ? std::get<2>(m_DataSets[index]) : DataSet{};
}

// Linux XP2 RVA 0x2d3c0b0
bool GameSummaryRepository::HasDataSetValues(uint index) const {
    return index < m_DataSets.size() && !std::get<2>(m_DataSets[index]).empty();
}

// Linux XP2 RVA 0x2d3c490
bool GameSummaryRepository::GetDataSetValue(uint index, uint player, uint turn, GameCore::FixedPoint & value) const {
    if (index >= m_DataSets.size()) return false;
    const auto& values = std::get<2>(m_DataSets[index]);
    unsigned previous = 0;
    for (auto it = values.rbegin(); it != values.rend(); ++it) {
        const auto& [owner, time, sample] = *it;
        if (owner != player) continue;
        if (time == turn) {
            value = sample;
            return true;
        }
        if (time > previous && time < turn) {
            previous = time;
            value = sample;
        }
    }
    return previous != 0;
}

// Linux XP2 RVA 0x2d3c550
bool GameSummaryRepository::SetDataSetValue(uint index, uint player, uint turn, GameCore::FixedPoint value) {
    if (index >= m_DataSets.size()) return false;
    std::get<2>(m_DataSets[index]).emplace_back(player, turn, value);
    return true;
}

// Linux XP2 RVA 0x2d3c6a0
GameCore::FixedPoint GameSummaryRepository::SumTurnDataForPlayer(uint index, uint player, uint turn) const {
    FixedPoint sum(0);
    if (index < m_DataSets.size()) {
        for (const auto& [owner, time, sample] : std::get<2>(m_DataSets[index]))
            if (owner == player && time <= turn) sum += sample;
    }
    return sum;
}

// Linux XP2 RVA 0x2d3c7d0
uint GameSummaryRepository::GetMomentCount() const {
    return unsigned(m_Moments.size());
}

} // namespace GameCore::Shared

namespace GameCore::Shared {

// Linux XP2 RVA 0x2a25a20
GameSummaryRepository::GameSummaryRepository() = default;

} // namespace GameCore::Shared
