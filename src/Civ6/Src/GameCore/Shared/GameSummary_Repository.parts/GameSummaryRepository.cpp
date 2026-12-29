#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.parts/GameSummaryRepository.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Shared/GameSummaryRepository.cpp.h"

#include <string>
#include <utility>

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
