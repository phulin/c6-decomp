#include "Serialization/CivKnowledgeStream.hpp"

#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "Serialization/Array.hpp"
#include "Serialization/KnowledgeStream.hpp"

namespace {
namespace ai = GameCore::AI;
namespace defs = GameCore::Definitions;
namespace wire = Simulation::MessageStream;

void readVersion(Serialization::IStream& in, unsigned expected) {
    unsigned version;
    wire::Read(in.bytes, version);
    if (version != expected) throw std::invalid_argument("unsupported AI knowledge version");
}

void writeRows(Serialization::OStream& out, const auto& rows) {
    wire::Write(out.bytes, unsigned(rows.size()));
    for (const auto& row : rows) {
        if constexpr (std::is_enum_v<std::remove_cvref_t<decltype(row)>>) wire::Write(out.bytes, row);
        else out << row;
    }
}

void readRows(Serialization::IStream& in, auto& rows) {
    rows.clear();
    unsigned n;
    wire::Read(in.bytes, n);
    if (n > INT32_MAX) throw std::invalid_argument("invalid AI knowledge length");
    for (unsigned i = 0; i < n; ++i) {
        auto& row = rows.emplace_back();
        if constexpr (std::is_enum_v<std::remove_cvref_t<decltype(row)>>) wire::Read(in.bytes, row);
        else in >> row;
    }
}

void writeTable(Serialization::OStream& out, const auto& rows, const auto& definitions) {
    if (rows.size() < definitions.GetCount()) throw std::logic_error("incomplete knowledge table");
    Serialization::WriteIndexHashArray(out.bytes, rows.data(), definitions);
}

void readTable(Serialization::IStream& in, auto& rows, const auto& definitions) {
    rows.resize(definitions.GetCount());
    Serialization::ReadIndexHashArray(in.bytes, rows.data(), definitions);
}
} // namespace

namespace Serialization {

// Linux XP2 RVA 0x1ffcd90
OStream& operator<<(OStream& out, const ai::DistrictDefenses& district) {
    wire::Write(out.bytes, 2u);
    wire::Write(out.bytes, district.DistrictId);
    WriteIndexToHash(out.bytes, unsigned(district.District), defs::GetDistrictDefinitions());
    wire::Write(out.bytes, district.Location);
    Write(out.bytes, district.GarrisonDefense);
    Write(out.bytes, district.OuterDefense);
    Write(out.bytes, district.AttackStrength);
    return out;
}

// Linux XP2 RVA 0x1ffce10
IStream& operator>>(IStream& in, ai::DistrictDefenses& district) {
    readVersion(in, 2);
    wire::Read(in.bytes, district.DistrictId);
    district.District = GameCore::DistrictTypes(ReadHashToIndex(in.bytes, defs::GetDistrictDefinitions()));
    wire::Read(in.bytes, district.Location);
    Read(in.bytes, district.GarrisonDefense);
    Read(in.bytes, district.OuterDefense);
    Read(in.bytes, district.AttackStrength);
    return in;
}

// Linux XP2 RVA 0x1ffc7c0
OStream& operator<<(OStream& out, const ai::CityKnowledge& city) {
    city.Write(out);
    return out;
}

// Linux XP2 RVA 0x1ffc970
IStream& operator>>(IStream& in, ai::CityKnowledge& city) {
    city.Read(in);
    return in;
}

// Linux XP2 RVA 0x1ffd300
OStream& operator<<(OStream& out, const ai::CivKnowledge& knowledge) {
    knowledge.Write(out);
    return out;
}

// Linux XP2 RVA 0x1ffd410
IStream& operator>>(IStream& in, ai::CivKnowledge& knowledge) {
    knowledge.Read(in);
    return in;
}

} // namespace Serialization

namespace GameCore::AI {

// Linux XP2 RVA 0x1ffc7e0
void CityKnowledge::Write(Serialization::OStream& out) const {
    wire::Write(out.bytes, 7u);
    wire::Write(out.bytes, m_id.GetOwner());
    wire::Write(out.bytes, m_id.GetID());
    wire::Write(out.bytes, m_turnsSinceObservation);
    wire::Write(out.bytes, m_population);
    wire::Write(out.bytes, m_location);
    wire::Write(out.bytes, m_region);
    wire::Write(out.bytes, m_isOriginalCapital);
    wire::Write(out.bytes, m_isCapital);
    wire::Write(out.bytes, m_isOccupied);
    Serialization::WriteIndexToHash(out.bytes, unsigned(m_cityReligion), defs::GetReligionDefinitions());
    Serialization::Write(out.bytes, m_currentLoyalty);
    Serialization::Write(out.bytes, m_loyaltyChangePerTurn);
    wire::Write(out.bytes, m_nextCivIdentity);
    writeRows(out, m_cityDefenses);
    writeTable(out, m_expectedYield, defs::GetYieldDefinitions());
    writeTable(out, m_hasBuildings, defs::GetBuildingDefinitions());
    writeTable(out, m_buildingsInProgress, defs::GetBuildingDefinitions());
    writeTable(out, m_cityDistricts, defs::GetDistrictDefinitions());
    writeRows(out, m_greatWorksInCity);
    writeTable(out, m_ownedResources.get(), defs::GetResourceDefinitions());
}

// Linux XP2 RVA 0x1ffc990
void CityKnowledge::Read(Serialization::IStream& in) {
    readVersion(in, 7);
    PlayerTypes owner;
    unsigned id;
    wire::Read(in.bytes, owner);
    wire::Read(in.bytes, id);
    m_id = Player::CityID(owner, id);
    wire::Read(in.bytes, m_turnsSinceObservation);
    wire::Read(in.bytes, m_population);
    wire::Read(in.bytes, m_location);
    wire::Read(in.bytes, m_region);
    wire::Read(in.bytes, m_isOriginalCapital);
    wire::Read(in.bytes, m_isCapital);
    wire::Read(in.bytes, m_isOccupied);
    m_cityReligion = ReligionTypes(Serialization::ReadHashToIndex(in.bytes, defs::GetReligionDefinitions()));
    Serialization::Read(in.bytes, m_currentLoyalty);
    Serialization::Read(in.bytes, m_loyaltyChangePerTurn);
    wire::Read(in.bytes, m_nextCivIdentity);
    readRows(in, m_cityDefenses);
    readTable(in, m_expectedYield, defs::GetYieldDefinitions());
    readTable(in, m_hasBuildings, defs::GetBuildingDefinitions());
    readTable(in, m_buildingsInProgress, defs::GetBuildingDefinitions());
    readTable(in, m_cityDistricts, defs::GetDistrictDefinitions());
    readRows(in, m_greatWorksInCity);
    m_ownedResources.Reset();
    readTable(in, m_ownedResources.edit(), defs::GetResourceDefinitions());
}

// Linux XP2 RVA 0x1ffd320
void CivKnowledge::Write(Serialization::OStream& out) const {
    wire::Write(out.bytes, 7u);
    wire::Write(out.bytes, m_owner);
    writeRows(out, m_knownCities);
    writeRows(out, m_barbarians);
    writeRows(out, m_playerKnowledge);
    writeTable(out, m_totalHostileArmiesOfType.get(), defs::GetUnitDefinitions());
    writeRows(out, m_warKnowledge);
    writeRows(out, m_playerArmies);
    out << m_tradeKnowledge;
    writeTable(out, m_yieldAverage, defs::GetYieldDefinitions());
    writeTable(out, m_yieldError, defs::GetYieldDefinitions());
}

// Linux XP2 RVA 0x1ffd430
void CivKnowledge::Read(Serialization::IStream& in) {
    readVersion(in, 7);
    wire::Read(in.bytes, m_owner);
    readRows(in, m_knownCities);
    readRows(in, m_barbarians);
    readRows(in, m_playerKnowledge);
    m_totalHostileArmiesOfType.Reset(0);
    readTable(in, m_totalHostileArmiesOfType.edit(), defs::GetUnitDefinitions());
    readRows(in, m_warKnowledge);
    unsigned count;
    wire::Read(in.bytes, count);
    for (unsigned i = 0; i < count; ++i) {
        if (i < m_playerArmies.size()) in >> m_playerArmies[i];
        else {
            ArmyKnowledge extra;
            in >> extra;
        }
    }
    in >> m_tradeKnowledge;
    m_playerKnowledge.resize(64);
    m_warKnowledge.resize(64);
    m_yieldAverage.resize(defs::GetYieldDefinitions().GetCount(), FixedPointT<8>(0));
    m_yieldError.resize(defs::GetYieldDefinitions().GetCount(), FixedPointT<8>(0));
    readTable(in, m_yieldAverage, defs::GetYieldDefinitions());
    readTable(in, m_yieldError, defs::GetYieldDefinitions());
}

} // namespace GameCore::AI
