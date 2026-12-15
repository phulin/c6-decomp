#include "GameCore/Player/WMDs.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/Array.hpp"
#include "Serialization/Stream.hpp"

#include <stdexcept>

namespace GameCore::Player {

const WMDs::Counts& WMDs::counts() const { return m_aiWMDs.m_value; }
WMDs::Counts& WMDs::edit_counts() { return m_aiWMDs.edit(); }

} // namespace GameCore::Player

namespace Serialization {
namespace {

const GameCore::Definition::WMDCollection& catalog(std::size_t size) {
    if (!GameCore::Context::Globals::GetContext() || !GameCore::Context::Globals::GetDefinitions())
        throw std::invalid_argument("missing player inventory definitions");
    const auto& rows = GameCore::Definitions::GetWMDDefinitions();
    if (rows.GetCount() != size) throw std::invalid_argument("player inventory size differs from definitions");
    return rows;
}

} // namespace

// Linux XP2 RVA 0x2bc5fb0
OStream& operator<<(OStream& out, const GameCore::Player::WMDs& state) {
    Simulation::MessageStream::Write(out.bytes, 1);
    const auto& values = state.counts();
    WriteIndexHashArray(out.bytes, values.data(), catalog(values.size()));
    return out;
}

// Linux XP2 RVA 0x2bc6000
IStream& operator>>(IStream& in, GameCore::Player::WMDs& state) {
    int version;
    Simulation::MessageStream::Read(in.bytes, version);
    auto& values = state.edit_counts();
    ReadIndexHashArray(in.bytes, values.data(), catalog(values.size()));
    return in;
}

} // namespace Serialization
