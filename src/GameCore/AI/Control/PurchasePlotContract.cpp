#include "Serialization/MessageStream.hpp"
#include "Serialization/TradeGraphStream.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/AI/Control/PurchasePlotContract.hpp"
#include "GameCore/AI/Control/Handle.hpp"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200cd80
PurchasePlotContract::PurchasePlotContract()
    : m_purchasePlot("m_purchasePlot", m_syncArchive, PlotCoord::Default()) {}

// Linux XP2 RVA 0x200ce00
GameCore::AI::Control::Handle PurchasePlotContract::Initialize(const GameCore::PlotCoord & location, GameCore::PlayerTypes player, GameCore::IDType owner, int priority) {
    m_purchasePlot.edit() = location;
    return InitializeBase(player, owner, priority);
}

// Linux XP2 RVA 0x200ce50
bool PurchasePlotContract::Execute(GameCore::AI::Economic & controller) {
    return controller.TryPurchasePlot(m_purchasePlot.m_value);
}

// Linux XP2 RVA 0x200ce70
bool PurchasePlotContract::Update(const GameCore::AI::Economic & controller) {
    const auto* map = Context::Globals::GetMap();
    return map && map->GetCityAttributes(m_purchasePlot.m_value).GetPlayer() == -1;
}

// Linux XP2 RVA 0x200cea0
bool PurchasePlotContract::Validate(const GameCore::AI::Economic & controller) const {
    return controller.CanPurchasePlot(m_purchasePlot.m_value);
}

// Linux XP2 RVA 0x200cec0
void PurchasePlotContract::Read(Serialization::IStream & stream) {
    Contract::Read(stream);
    auto& in = stream.bytes;
    unsigned version;
    Simulation::MessageStream::Read(in, version);
    if (version != 1) throw std::invalid_argument("unsupported XP2 PurchasePlotContract version");
    readPayload(in);
}

void PurchasePlotContract::loadArchiveFields(Serialization::IStream& stream) {
    Contract::loadArchiveFields(stream);
    readPayload(stream.bytes);
}

void PurchasePlotContract::readPayload(std::istream& in) {
    Simulation::MessageStream::Read(in, m_purchasePlot.m_value);
}

// Linux XP2 RVA 0x200cf00
void PurchasePlotContract::Write(Serialization::OStream & stream) const {
    Contract::Write(stream);
    auto& out = stream.bytes;
    Simulation::MessageStream::Write(out, 1u);
    Simulation::MessageStream::Write(out, m_purchasePlot.m_value);
}

// Linux XP2 RVA 0x200e7c0
// Linux XP2 RVA 0x200e7f0
PurchasePlotContract::~PurchasePlotContract() = default;

} // namespace GameCore::AI::Control
