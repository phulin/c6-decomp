#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/GameSummary/Repository.cpp.h"
#include <string>
#include <utility>

static const uint32_t GameSummaryNewRepository_CurrentVersion = 0;

static const char* const Repository_Guard = "GAME_SUMMARY";

namespace Serialization {

// Linux XP2 RVA 0x2d34940
OStream & operator<<(OStream & saveTo, const GameCore::GameSummary::Repository & readFrom) {
    std::string scratch_value;
    // Linux XP2 RVA 0x2d34e60
    auto WritePooledString = [&](const GameCore::GameSummary::InternedString & value) {
        scratch_value.clear();
        if (!value.empty()) {
            const char * pooledString = value.c_str();
            scratch_value.assign(pooledString);
        }
        saveTo << scratch_value;
    };
    std::string guard(Repository_Guard);
    saveTo << guard;
    saveTo << GameSummaryNewRepository_CurrentVersion;
    saveTo << readFrom.m_LastObjectId;
    saveTo << static_cast<uint32_t>(readFrom.m_RulesetTypes.size());
    for (const auto & rs : readFrom.m_RulesetTypes) {
        WritePooledString(rs.Type);
        WritePooledString(rs.Kind);
        WritePooledString(rs.Name);
        WritePooledString(rs.Icon);
    }
    saveTo << static_cast<uint32_t>(readFrom.m_Objects.size());
    for (const auto & o : readFrom.m_Objects) {
        saveTo << o.Id;
        saveTo << o.OwnerPlayer;
        WritePooledString(o.Type);
        WritePooledString(o.Name);
        saveTo << o.ComponentId;
        saveTo << o.PlotIndex;
        WritePooledString(o.ExtraData);
        WritePooledString(o.Icon);
    }
    uint32_t dataPointCount = 0;
    for (const auto & o : readFrom.m_DataPoints) {
        if (o.IsValid()) ++dataPointCount;
    }
    saveTo << dataPointCount;
    for (const auto & o : readFrom.m_DataPoints) {
        if (o.IsValid()) {
            const auto & dp = o.Get();
            WritePooledString(dp.Id);
            saveTo << dp.ObjectId;
            saveTo << dp.ValueObjectId;
            saveTo << dp.ValueNumeric.IsValid();
            saveTo << (dp.ValueNumeric.IsValid() ? dp.ValueNumeric.Get() : 0);
            WritePooledString(dp.ValueString);
            WritePooledString(dp.ValueType);
        }
    }
    uint32_t dataSetCount = 0;
    for (const auto & o : readFrom.m_DataSets) {
        if (o.IsValid()) ++dataSetCount;
    }
    saveTo << dataSetCount;
    for (const auto & o : readFrom.m_DataSets) {
        if (o.IsValid()) {
            const auto & ds = o.Get();
            WritePooledString(ds.Id);
            saveTo << ds.ObjectId;
            WritePooledString(ds.Type);
            saveTo << static_cast<uint32_t>(ds.Values.size());
            for (const auto & v : ds.Values) {
                saveTo << v.first;
                saveTo << v.second;
            }
        }
    }
    saveTo << guard;
    return saveTo;
}

// Linux XP2 RVA 0x2d34ee0
IStream & operator>>(IStream & loadFrom, GameCore::GameSummary::Repository & writeTo) {
    const std::string guard(Repository_Guard);
    std::string startGuardValue;
    loadFrom >> startGuardValue;
    std::string scratch_value;
    // Linux XP2 RVA 0x2d35450
    auto ReadPooledString = [&scratch_value, &loadFrom, &writeTo](GameCore::GameSummary::InternedString & value) {
        scratch_value.clear();
        loadFrom >> scratch_value;
        value = writeTo.PoolString(scratch_value.c_str());
    };
    uint iVersion;
    loadFrom >> iVersion;
    loadFrom >> writeTo.m_LastObjectId;
    uint32_t rulesetTypeCount = 0;
    loadFrom >> rulesetTypeCount;
    for (uint32_t i = 0; i < rulesetTypeCount; ++i) {
        std::string type;
        GameCore::GameSummary::RulesetType r;
        ReadPooledString(r.Type);
        ReadPooledString(r.Kind);
        ReadPooledString(r.Name);
        ReadPooledString(r.Icon);
        writeTo.m_RulesetTypes.push_back(std::move(r));
    }
    uint32_t objectCount = 0;
    loadFrom >> objectCount;
    for (uint32_t i = 0; i < objectCount; ++i) {
        GameCore::GameSummary::Object o;
        loadFrom >> o.Id;
        loadFrom >> o.OwnerPlayer;
        ReadPooledString(o.Type);
        ReadPooledString(o.Name);
        loadFrom >> o.ComponentId;
        loadFrom >> o.PlotIndex;
        ReadPooledString(o.ExtraData);
        ReadPooledString(o.Icon);
        writeTo.m_Objects.push_back(std::move(o));
    }
    uint32_t dataPointCount = 0;
    loadFrom >> dataPointCount;
    for (uint32_t i = 0; i < dataPointCount; ++i) {
        bool numericValid = false;
        int numericValue = 0;
        GameCore::GameSummary::DataPoint dp;
        ReadPooledString(dp.Id);
        loadFrom >> dp.ObjectId;
        loadFrom >> dp.ValueObjectId;
        loadFrom >> numericValid;
        loadFrom >> numericValue;
        ReadPooledString(dp.ValueString);
        ReadPooledString(dp.ValueType);
        if (numericValid) dp.ValueNumeric.Assign(numericValue);
        writeTo.m_DataPoints.push_back(dp);
    }
    uint32_t dataSetCount = 0;
    loadFrom >> dataSetCount;
    for (uint32_t i = 0; i < dataSetCount; ++i) {
        GameCore::GameSummary::DataSet ds;
        ReadPooledString(ds.Id);
        loadFrom >> ds.ObjectId;
        ReadPooledString(ds.Type);
        uint32_t valueCount = 0;
        loadFrom >> valueCount;
        for (uint32_t j = 0; j < valueCount; ++j) {
            int x = 0;
            int y = 0;
            loadFrom >> x;
            loadFrom >> y;
            ds.SetValue(x, y);
        }
        writeTo.m_DataSets.push_back(ds);
    }
    std::string endGuardValue;
    loadFrom >> endGuardValue;
    return loadFrom;
}

} // namespace Serialization
