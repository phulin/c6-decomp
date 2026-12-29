#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.parts/GameSummaryRepository.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include <string>
#include <utility>
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.parts/GameSummaryRepository.auto.inl"

static const uint32_t GameSummaryRepository_CurrentVersion = 3;

static const char* const GameSummaryRepository_Guard = "GAME_SUMMARY";

namespace Serialization {

// Linux XP2 RVA 0x2d3a900
OStream & operator<<(OStream & saveTo, const GameCore::Shared::GameSummaryRepository & readFrom) {
    std::string guard(GameSummaryRepository_Guard);
    saveTo << guard;
    saveTo << GameSummaryRepository_CurrentVersion;
    saveTo << static_cast<uint32_t>(readFrom.m_DataSets.size());
    for (const auto & ds : readFrom.m_DataSets) {
        const auto & data = std::get<2>(ds);
        const auto & displayInfo = std::get<1>(ds);
        saveTo << std::get<0>(ds);
        saveTo << std::get<0>(displayInfo);
        saveTo << std::get<1>(displayInfo);
        saveTo << std::get<2>(displayInfo);
        saveTo << std::get<3>(displayInfo);
        saveTo << static_cast<uint32_t>(data.size());
        for (const auto & d : data) {
            saveTo << std::get<0>(d);
            saveTo << std::get<1>(d);
            saveTo << std::get<2>(d);
        }
    }
    saveTo << static_cast<uint32_t>(readFrom.m_Moments.size());
    for (const auto & moment : readFrom.m_Moments) {
        saveTo << moment.Turn;
        saveTo << static_cast<uint32_t>(moment.Type);
        saveTo << moment.Text;
        saveTo << moment.Player1;
        saveTo << moment.Player2;
        saveTo << moment.PlotIndex;
        saveTo << moment.Data1;
        saveTo << moment.Data2;
    }
    saveTo << static_cast<uint32_t>(readFrom.m_PlotStates.size());
    for (const auto & plot_state : readFrom.m_PlotStates) {
        saveTo << std::get<0>(plot_state);
        saveTo << std::get<1>(plot_state);
        const auto & state = std::get<2>(plot_state);
        saveTo << state.TerrainType;
        saveTo << state.FeatureType;
        saveTo << state.ResourceType;
        saveTo << state.ConstructionType;
        saveTo << state.OwnerId;
        saveTo << state.Pillaged;
    }
    saveTo << guard;
    return saveTo;
}

// Linux XP2 RVA 0x2d3ac30
IStream & operator>>(IStream & loadFrom, GameCore::Shared::GameSummaryRepository & writeTo) {
    const std::string guard(GameSummaryRepository_Guard);
    std::string startGuardValue;
    loadFrom >> startGuardValue;
    uint iVersion;
    loadFrom >> iVersion;
    uint dataset_count = 0;
    loadFrom >> dataset_count;
    writeTo.m_DataSets.clear();
    writeTo.m_DataSets.reserve(dataset_count);
    for (uint i = 0; i < dataset_count; ++i) {
        std::string name;
        std::string displayName;
        std::string displayDesc;
        bool visible = true;
        uint dataCollection = 2;
        uint count = 0;
        loadFrom >> name;
        loadFrom >> displayName;
        loadFrom >> displayDesc;
        if (iVersion >= 2) {
            loadFrom >> visible;
            dataCollection = 1;
            if (iVersion >= 3) loadFrom >> dataCollection;
        }
        loadFrom >> count;
        GameCore::Shared::GameSummaryRepository::DataSet ds;
        ds.reserve(count);
        for (uint j = 0; j < count; ++j) {
            uint turn = 0;
            uint player = 0;
            GameCore::FixedPoint value;
            loadFrom >> player;
            loadFrom >> turn;
            loadFrom >> value;
            ds.emplace_back(player, turn, value);
        }
        GameCore::Shared::GameSummaryRepository::DisplayInfo displayInfo(displayName, displayDesc, visible, static_cast<GameCore::Shared::GameSummaryRepository::CollectionType>(dataCollection));
        writeTo.m_DataSets.emplace_back(std::move(name), std::move(displayInfo), std::move(ds));
    }
    uint moment_count = 0;
    loadFrom >> moment_count;
    writeTo.m_Moments.clear();
    writeTo.m_Moments.reserve(moment_count);
    for (uint i = 0; i < moment_count; ++i) {
        GameCore::Shared::GameSummaryRepository::Moment moment;
        loadFrom >> moment.Turn;
        uint momentType = 0;
        loadFrom >> momentType;
        moment.Type = static_cast<GameCore::Shared::GameSummaryRepository::MomentType>(momentType);
        loadFrom >> moment.Text;
        loadFrom >> moment.Player1;
        loadFrom >> moment.Player2;
        loadFrom >> moment.PlotIndex;
        loadFrom >> moment.Data1;
        loadFrom >> moment.Data2;
        writeTo.m_Moments.push_back(std::move(moment));
    }
    uint plot_state_count = 0;
    loadFrom >> plot_state_count;
    writeTo.m_PlotStates.clear();
    writeTo.m_PlotStates.reserve(plot_state_count);
    for (uint i = 0; i < plot_state_count; ++i) {
        uint turn = 0;
        uint plotIndex = 0;
        GameCore::Shared::GameSummaryRepository::PlotState plotState;
        loadFrom >> turn;
        loadFrom >> plotIndex;
        loadFrom >> plotState.TerrainType;
        loadFrom >> plotState.FeatureType;
        loadFrom >> plotState.ResourceType;
        loadFrom >> plotState.ConstructionType;
        loadFrom >> plotState.OwnerId;
        loadFrom >> plotState.Pillaged;
        writeTo.m_PlotStates.emplace_back(turn, plotIndex, std::move(plotState));
    }
    std::string endGuardValue;
    loadFrom >> endGuardValue;
    return loadFrom;
}

} // namespace Serialization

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
