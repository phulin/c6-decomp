#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.parts/GameSummaryRepository.inl"
#include "au/GameCore/Shared/GameSummaryRepository.cpp.h"

namespace GameCore::Shared {

// Linux XP2 RVA 0x2d3b3f0
GameSummaryRepository::Moment::Moment()
    : Turn(0), Type(MomentType::None), Player1(NoPlayer), Player2(NoPlayer),
      PlotIndex(NoPlot), Data1(-1), Data2(-1) {}

// Linux XP2 RVA 0x2d3b500
GameSummaryRepository::PlotState::PlotState()
    : TerrainType(NoType), FeatureType(NoType), ResourceType(NoType),
      ConstructionType(NoType), OwnerId(NoPlayer), Pillaged(false) {}

// Linux XP2 RVA 0x2d3b780
uint GameSummaryRepository::AddDataSet(std::string name, std::string locName, std::string locDescription, bool visible, GameCore::Shared::GameSummaryRepository::CollectionType dataCollectionType) {
    // Linux XP2 RVA 0x2d3c950
    auto existing = std::find_if(m_DataSets.begin(), m_DataSets.end(), [&name](decltype(m_DataSets)::value_type& dataSet) {
        return std::get<0>(dataSet) == name;
    });
    if (existing != m_DataSets.end())
        return static_cast<uint>(existing - m_DataSets.begin());

    auto displayInfo = std::make_tuple(locName, locDescription, visible, dataCollectionType);
    {
        DataSet values;
        m_DataSets.emplace_back(std::move(name), std::move(displayInfo), std::move(values));
    }
    return static_cast<uint>(m_DataSets.size() - 1);
}

// Linux XP2 RVA 0x2d3ba40
bool GameSummaryRepository::UpdateDataSetDisplayInfo(uint index, std::string locName, std::string locDescription, bool visible, GameCore::Shared::GameSummaryRepository::CollectionType dataCollectionType) {
    if (index < m_DataSets.size()) {
        auto displayInfo = std::make_tuple(locName, locDescription, visible, dataCollectionType);
        auto& current = std::get<1>(m_DataSets[index]);
        std::get<0>(current) = std::get<0>(displayInfo);
        std::get<1>(current) = std::get<1>(displayInfo);
        std::get<2>(current) = std::get<2>(displayInfo);
        std::get<3>(current) = std::get<3>(displayInfo);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d3be80
uint GameSummaryRepository::GetDataSetCount() const {
    return unsigned(m_DataSets.size());
}

// Linux XP2 RVA 0x2d3bf00
bool GameSummaryRepository::ClearDataSets() {
    m_DataSets.erase(m_DataSets.begin(), m_DataSets.end());
    return m_DataSets.end() == m_DataSets.begin();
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
    if (index < m_DataSets.size()) return std::get<2>(m_DataSets[index]).size() != 0;
    return false;
}

// Linux XP2 RVA 0x2d3c490
bool GameSummaryRepository::GetDataSetValue(uint index, uint player, uint turn, GameCore::FixedPoint & value) const {
    if (index < m_DataSets.size()) {
        const auto& values = std::get<2>(m_DataSets[index]);
        unsigned previous = 0;
        bool found = false;
        for (auto it = values.rbegin(); it != values.rend(); ++it) {
            const auto& c6b5 = *it; auto& owner = std::get<0>(c6b5); (void)owner; auto& time = std::get<1>(c6b5); (void)time; auto& sample = std::get<2>(c6b5); (void)sample;
            if (owner == player) {
                if (time == turn) {
                    value = sample;
                    return true;
                }
                if (time > previous && time < turn) {
                    previous = time;
                    value = sample;
                    found = true;
                }
            }
        }
        return found;
    }
    return false;
}

// Linux XP2 RVA 0x2d3c550
bool GameSummaryRepository::SetDataSetValue(uint index, uint player, uint turn, GameCore::FixedPoint value) {
    if (index < m_DataSets.size()) {
        std::get<2>(m_DataSets[index]).emplace_back(player, turn, value);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d3c5e0
bool GameSummaryRepository::AddValueToDataSet(uint index, uint player, uint turn, GameCore::FixedPoint value) {
    if (index < m_DataSets.size()) {
        auto& values = std::get<2>(m_DataSets[index]);
        unsigned previous = 0;
        auto position = values.cend();
        for (auto it = values.rbegin(); it != values.rend(); ++it) {
            auto& c6b6 = *it; auto& owner = std::get<0>(c6b6); (void)owner; auto& time = std::get<1>(c6b6); (void)time; auto& sample = std::get<2>(c6b6); (void)sample;
            if (owner == player) {
                if (time == turn) {
                    sample += value;
                    return true;
                }
                if (time > previous && time < turn) {
                    previous = time;
                    position = it.base();
                }
            }
        }
        values.emplace(position, player, turn, value);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d3c6a0
GameCore::FixedPoint GameSummaryRepository::SumTurnDataForPlayer(uint index, uint player, uint turn) const {
    FixedPoint sum(0);
    if (index < m_DataSets.size()) {
        const auto& values = std::get<2>(m_DataSets[index]);
        for (auto it = values.begin(); it != values.end(); ++it) {
            const auto& entry = *it;
            if (std::get<0>(entry) == player && std::get<1>(entry) <= turn)
                sum += std::get<2>(entry);
        }
    }
    return sum;
}

} // namespace GameCore::Shared

#ifdef _MSC_VER
#include <map>

namespace GameCore::Shared {

const char* GameSummaryRepository::GetDataSetDisplayName(uint index) const {
    return index < m_DataSets.size() ? std::get<0>(std::get<1>(m_DataSets[index])).c_str() : nullptr;
}

const char* GameSummaryRepository::GetDataSetDisplayDescription(uint index) const {
    return index < m_DataSets.size() ? std::get<1>(std::get<1>(m_DataSets[index])).c_str() : nullptr;
}

bool GameSummaryRepository::GetDataSetVisible(uint index) const {
    return index < m_DataSets.size() && std::get<2>(std::get<1>(m_DataSets[index]));
}

// Linux XP2 RVA 0x2d3c0f0
GameSummaryRepository::DataSet GameSummaryRepository::CoalesceDataSet(
    uint index, uint initialTurn, uint finalTurn) const {
    DataSet result;
    if (index >= m_DataSets.size()) return result;
    const auto& data = m_DataSets[index];
    const auto type = std::get<3>(std::get<1>(data));
    std::map<uint, std::pair<uint, FixedPoint>> previous;
    for (const auto& sample : std::get<2>(data)) {
        const auto player = std::get<0>(sample);
        const auto turn = std::get<1>(sample);
        auto& last = previous.emplace(player, std::make_pair(initialTurn, FixedPoint(0))).first->second;
        for (uint t = last.first; t < turn; ++t)
            result.emplace_back(player, t, last.second);
        last.first = turn;
        if (type == CollectionType::DATA_DELTA)
            last.second += std::get<2>(sample);
        else
            last.second = std::get<2>(sample);
        result.emplace_back(player, turn, last.second);
    }
    for (const auto& entry : previous) {
        const auto& last = entry.second;
        for (uint t = last.first; t < finalTurn; ++t)
            result.emplace_back(entry.first, t, last.second);
    }
    return result;
}

} // namespace GameCore::Shared
#endif
