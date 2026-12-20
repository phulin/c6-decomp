#include "Serialization/GlobalAiStream.hpp"

#include "GameCore/AI/Espionage.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/Array.hpp"
#include "Serialization/GameStream.hpp"
#include "Serialization/PlayerID.hpp"
#include "Serialization/TradeGraphStream.hpp"

#include <bit>
#include <memory>
#include <stdexcept>

namespace {
namespace ai = GameCore::AI;
namespace defs = GameCore::Definitions;
using Globals = GameCore::Context::Globals;
using Simulation::MessageStream::Read;
using Simulation::MessageStream::Write;
using Serialization::Read;
using Serialization::Write;

void version(std::istream& in, int expected) {
    int saved;
    Read(in, saved);
    if (saved != expected) throw std::invalid_argument("unsupported global AI record version");
}

void writeRows(std::ostream& out, const auto& rows, auto write) {
    Write(out, unsigned(rows.size()));
    for (const auto& row : rows) write(row);
}

unsigned count(std::istream& in) {
    unsigned size;
    Read(in, size);
    if (size > INT32_MAX) throw std::invalid_argument("invalid AI array size");
    return size;
}

void readRows(std::istream& in, auto& rows, auto read) {
    auto size = count(in);
    rows.clear();
    for (unsigned i = 0; i < size; ++i) read(rows.emplace_back());
}

void writeValues(std::ostream& out, const auto& rows) {
    writeRows(out, rows, [&](const auto& value) { Write(out, value); });
}

void readValues(std::istream& in, auto& rows) {
    readRows(in, rows, [&](auto& value) { Read(in, value); });
}

void writeYields(std::ostream& out, const auto& values) {
    const auto& yields = defs::GetYieldDefinitions();
    if (values.size() < yields.GetCount()) throw std::logic_error("missing AI yield values");
    Serialization::WriteIndexHashArray(out, values.data(), yields);
}

template<class T>
void readRoster(Serialization::IStream& in, auto& rows) {
    const auto size = count(in.bytes);
    rows.clear();
    for (unsigned i = 0; i < size; ++i) {
        auto row = std::make_unique<T>();
        in >> *row;
        rows.push_back(std::move(row));
    }
}
} // namespace

namespace Serialization {
using Simulation::MessageStream::Read;
using Simulation::MessageStream::Write;

// Linux XP2 RVA 0x20f41b0
OStream& operator<<(OStream& out, const ai::GlobalAi& global) {
    global.Write(out);
    return out;
}

// Linux XP2 RVA 0x20f42b0
IStream& operator>>(IStream& in, ai::GlobalAi& global) {
    global.Read(in);
    return in;
}

// Linux XP2 RVA 0x20f4140
OStream& operator<<(OStream& out, const ai::MayhemTracker& tracker) {
    Write(out.bytes, 1);
    Write(out.bytes, std::bit_cast<unsigned>(tracker.m_currentMayhem));
    return out;
}

// Linux XP2 RVA 0x20f4180
IStream& operator>>(IStream& in, ai::MayhemTracker& tracker) {
    version(in.bytes, 1);
    detail::ReadElement{}(in.bytes, tracker.m_currentMayhem);
    return in;
}

// Linux XP2 RVA 0x201c890
OStream& operator<<(OStream& out, const ai::Control::Factory& factory) {
    Write(out.bytes, 1);
    Write(out.bytes, factory.m_currentContractId);
    return out;
}

// Linux XP2 RVA 0x201c8d0
IStream& operator>>(IStream& in, ai::Control::Factory& factory) {
    version(in.bytes, 1);
    Read(in.bytes, factory.m_currentContractId);
    return in;
}

// Linux XP2 RVA 0x2d4fb10
OStream& operator<<(OStream& out, const ai::Control::ControlPriority& priority) {
    Write(out.bytes, int(priority));
    return out;
}

// Linux XP2 RVA 0x2d4fb40
IStream& operator>>(IStream& in, ai::Control::ControlPriority& priority) {
    Read(in.bytes, priority);
    return in;
}

// Linux XP2 RVA 0x20b9200
OStream& operator<<(OStream& out, const ai::EspionageManager& manager) {
    Write(out.bytes, 1);
    writeRows(out.bytes, manager.m_aPlayerEspionage, [&](const auto& row) { out << *row; });
    return out;
}

// Linux XP2 RVA 0x20b9280
IStream& operator>>(IStream& in, ai::EspionageManager& manager) {
    version(in.bytes, 1);
    readRoster<ai::Espionage>(in, manager.m_aPlayerEspionage);
    return in;
}

// Linux XP2 RVA 0x2182800
OStream& operator<<(OStream& out, const ai::ReligiousManager& manager) {
    Write(out.bytes, 2);
    writeRows(out.bytes, manager.m_aPlayerReligious, [&](const auto& row) { out << *row; });
    return out;
}

// Linux XP2 RVA 0x2182880
IStream& operator>>(IStream& in, ai::ReligiousManager& manager) {
    version(in.bytes, 2);
    readRoster<ai::Religious>(in, manager.m_aPlayerReligious);
    return in;
}

// Linux XP2 RVA 0x20af660
OStream& operator<<(OStream& out, const ai::EspionageCityAnalysis& row) {
    Write(out.bytes, 3);
    Write(out.bytes, row.m_cityId);
    Write(out.bytes, unsigned(std::size(row.m_actionValues)));
    for (const auto& value : row.m_actionValues) Write(out.bytes, value);
    Write(out.bytes, row.m_numCaptures);
    return out;
}

// Linux XP2 RVA 0x20af6c0
IStream& operator>>(IStream& in, ai::EspionageCityAnalysis& row) {
    version(in.bytes, 3);
    Read(in.bytes, row.m_cityId);
    ReadArrayVersioned(in.bytes, row.m_actionValues, std::size(row.m_actionValues), 3, 2, GameCore::FixedPoint{});
    Read(in.bytes, row.m_numCaptures);
    return in;
}

// Linux XP2 RVA 0x2171680
OStream& operator<<(OStream& out, const ai::BeliefAnalysis& row) {
    Write(out.bytes, 1);
    Write(out.bytes, row.m_player->GetID());
    WriteIndexToHash(out.bytes, unsigned(row.m_belief), defs::GetBeliefDefinitions());
    Write(out.bytes, row.m_beliefClass);
    Write(out.bytes, row.m_isTaken);
    Write(out.bytes, row.m_expectedBonusValue);
    return out;
}

// Linux XP2 RVA 0x2171710
IStream& operator>>(IStream& in, ai::BeliefAnalysis& row) {
    version(in.bytes, 1);
    GameCore::PlayerTypes owner;
    Read(in.bytes, owner);
    row.m_player = &Globals::GetPlayer(owner);
    row.m_belief = GameCore::BeliefTypes{ReadHashToIndex(in.bytes, defs::GetBeliefDefinitions())};
    Read(in.bytes, row.m_beliefClass);
    Read(in.bytes, row.m_isTaken);
    Read(in.bytes, row.m_expectedBonusValue);
    if (row.m_belief != GameCore::BeliefTypes{-1}) row.Initialize(row.m_belief, row.m_player);
    return in;
}

// Linux XP2 RVA 0x21718c0
OStream& operator<<(OStream& out, const ai::CityReligionAnalysis& row) {
    Write(out.bytes, 4);
    Write(out.bytes, row.CityId);
    Write(out.bytes, row.Location);
    Write(out.bytes, row.ReachableLocation);
    Write(out.bytes, row.ConversionScore);
    Write(out.bytes, row.CommittedConversionScore);
    Write(out.bytes, row.StrengthNeededForMajority);
    Write(out.bytes, row.AlreadyConverted);
    writeValues(out.bytes, row.AssignedUnits);
    return out;
}

// Linux XP2 RVA 0x2171950
IStream& operator>>(IStream& in, ai::CityReligionAnalysis& row) {
    version(in.bytes, 4);
    Read(in.bytes, row.CityId);
    Read(in.bytes, row.Location);
    Read(in.bytes, row.ReachableLocation);
    Read(in.bytes, row.ConversionScore);
    Read(in.bytes, row.CommittedConversionScore);
    Read(in.bytes, row.StrengthNeededForMajority);
    Read(in.bytes, row.AlreadyConverted);
    readValues(in.bytes, row.AssignedUnits);
    return in;
}

// Linux XP2 RVA 0x20af790
OStream& operator<<(OStream& out, const ai::Espionage& espionage) {
    espionage.writeFields(out);
    return out;
}

// Linux XP2 RVA 0x20af840
IStream& operator>>(IStream& in, ai::Espionage& espionage) {
    espionage.readFields(in);
    return in;
}

// Linux XP2 RVA 0x2171a40
OStream& operator<<(OStream& out, const ai::Religious& religious) {
    religious.writeFields(out);
    return out;
}

// Linux XP2 RVA 0x2171b50
IStream& operator>>(IStream& in, ai::Religious& religious) {
    religious.readFields(in);
    return in;
}

} // namespace Serialization

namespace GameCore::AI {

// FAutoArchive payloads follow registration order. The callback header
// has already selected the owner, so these have no roster version or player.
void Espionage::loadArchiveFields(void* owner, Serialization::IStream& in) {
    auto& ai = *static_cast<Espionage*>(owner);
    in >> ai.m_priority.m_value;
    readRows(in.bytes, ai.m_analyses.m_value, [&](auto& row) { in >> row; });
    readValues(in.bytes, ai.m_citySpyMemoryCityId.m_value);
    readValues(in.bytes, ai.m_citySpyMemoryCaptures.m_value);
    readValues(in.bytes, ai.m_citySpyMemoryTurn.m_value);
    readValues(in.bytes, ai.m_spyMissionsAgainstMe.m_value);
    Read(in.bytes, ai.m_doneOffTurn.m_value);
}

void Religious::loadArchiveFields(void* owner, Serialization::IStream& in) {
    auto& ai = *static_cast<Religious*>(owner);
    Read(in.bytes, ai.m_isInitialized.m_value);
    in >> ai.m_priority.m_value;
    ai.m_favoredReligion.m_value = ReligionTypes{Serialization::ReadHashToIndex(in.bytes, defs::GetReligionDefinitions())};
    Read(in.bytes, ai.m_mustFoundPantheon.m_value);
    Read(in.bytes, ai.m_isReligionComplete.m_value);
    Read(in.bytes, ai.m_onlyConvertOwnCities.m_value);
    readValues(in.bytes, ai.m_yieldPriorityBoost.m_value);
    readRows(in.bytes, ai.m_beliefAnalyzers.m_value, [&](auto& row) { in >> row; });
    auto& game = Globals::GetContext()->GetStream().game;
    auto& handles = ai.m_managedContracts.m_value;
    handles.clear();
    const auto size = count(in.bytes);
    handles.reserve(size);
    for (unsigned i = 0; i < size; ++i) in >> handles.emplace_back(game);
    auto& unit = ai.m_religiousUnitContract.m_value;
    unit = Control::Handle(game);
    in >> unit;
    readRows(in.bytes, ai.m_conversionInfo.m_value, [&](auto& row) { in >> row; });
}

void Espionage::writeFields(Serialization::OStream& out) const {
    Write(out.bytes, 4);
    Simulation::Initialization::WritePlayerID(out.bytes, m_player->GetID());
    out << m_priority.m_value;
    writeRows(out.bytes, m_analyses.m_value, [&](const auto& row) { out << row; });
    Write(out.bytes, m_doneOffTurn.m_value);
    writeValues(out.bytes, m_citySpyMemoryCityId.m_value);
    writeValues(out.bytes, m_citySpyMemoryCaptures.m_value);
    writeValues(out.bytes, m_citySpyMemoryTurn.m_value);
    writeValues(out.bytes, m_spyMissionsAgainstMe.m_value);
}

void Espionage::readFields(Serialization::IStream& in) {
    version(in.bytes, 4);
    int owner;
    Simulation::Initialization::ReadPlayerID(in.bytes, owner);
    m_player = Globals::GetContext()->GetStream().game.GetPlayerManager().GetPlayer(owner);
    if (!m_player) throw std::invalid_argument("unresolved espionage AI owner");
    in >> m_priority.edit();
    readRows(in.bytes, m_analyses.edit(), [&](auto& row) { in >> row; });
    Read(in.bytes, m_doneOffTurn.edit());
    readValues(in.bytes, m_citySpyMemoryCityId.edit());
    readValues(in.bytes, m_citySpyMemoryCaptures.edit());
    readValues(in.bytes, m_citySpyMemoryTurn.edit());
    auto& missions = m_spyMissionsAgainstMe.edit();
    readValues(in.bytes, missions);
    missions.resize(unsigned(EspionageAct::NUM_ESPIONAGE_ACTIONS));
    InitializeSignals();
    InitArchive();
    m_Initialized = true;
}

void Religious::writeFields(Serialization::OStream& out) const {
    Write(out.bytes, 6);
    Write(out.bytes, m_isInitialized.m_value);
    if (!m_isInitialized.m_value) return;
    Simulation::Initialization::WritePlayerID(out.bytes, m_player->GetID());
    Serialization::WriteIndexToHash(out.bytes, unsigned(m_favoredReligion.m_value), defs::GetReligionDefinitions());
    Write(out.bytes, m_isReligionComplete.m_value);
    const auto& beliefs = defs::GetBeliefDefinitions();
    if (m_beliefAnalyzers.m_value.size() != beliefs.GetCount()) throw std::logic_error("missing AI belief analyses");
    Serialization::WriteIndexHashArray(out.bytes, m_beliefAnalyzers.m_value.data(), beliefs,
        [&](std::ostream&, const auto& row) { out << row; });
    writeRows(out.bytes, m_managedContracts.m_value, [&](const auto& handle) { out << handle; });
    out << m_religiousUnitContract.m_value;
    Write(out.bytes, m_onlyConvertOwnCities.m_value);
    writeRows(out.bytes, m_conversionInfo.m_value, [&](const auto& row) { out << row; });
    writeYields(out.bytes, m_yieldPriorityBoost.m_value);
}

void Religious::readFields(Serialization::IStream& in) {
    version(in.bytes, 6);
    Read(in.bytes, m_isInitialized.edit());
    if (!m_isInitialized.m_value) return;
    unsigned owner;
    Read(in.bytes, owner);
    Initialize(&Globals::GetPlayer(static_cast<PlayerTypes>(owner)));
    m_favoredReligion.edit() = ReligionTypes{Serialization::ReadHashToIndex(in.bytes, defs::GetReligionDefinitions())};
    Read(in.bytes, m_isReligionComplete.edit());
    Serialization::ReadIndexHashArray(in.bytes, m_beliefAnalyzers.edit().data(), defs::GetBeliefDefinitions(),
        [&](std::istream&, auto& row) { in >> row; });
    InitializeBeliefAnalyzers();
    auto& game = Globals::GetContext()->GetStream().game;
    auto& handles = m_managedContracts.edit();
    handles.clear();
    const auto size = count(in.bytes);
    // Growing a Types::Vector copies handles, which would lose unresolved IDs.
    handles.reserve(size);
    for (unsigned i = 0; i < size; ++i) in >> handles.emplace_back(game);
    auto& unit = m_religiousUnitContract.edit();
    unit = Control::Handle(game);
    in >> unit;
    Read(in.bytes, m_onlyConvertOwnCities.edit());
    readRows(in.bytes, m_conversionInfo.edit(), [&](auto& row) { in >> row; });
    Serialization::ReadIndexHashArray(in.bytes, m_yieldPriorityBoost.edit().data(), defs::GetYieldDefinitions());
}

} // namespace GameCore::AI
