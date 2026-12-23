#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "Serialization/FieldStreams.inl"
#include "GameCore/AI/Control/PurchasePlotContract.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Economic.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200cd80
PurchasePlotContract::PurchasePlotContract()
    : m_purchasePlot("m_purchasePlot", m_syncArchive) {}

// Linux XP2 RVA 0x200ce00
GameCore::AI::Control::Handle PurchasePlotContract::Initialize(const GameCore::PlotCoord & location, GameCore::PlayerTypes player, GameCore::IDType owner, int priority) {
    m_purchasePlot = location;
    return InitializeBase(player, owner, priority);
}

// Linux XP2 RVA 0x200cec0
void PurchasePlotContract::Read(Serialization::IStream& stream) {
    Contract::Read(stream);
    unsigned version;
    stream >> version;
    stream >> m_purchasePlot;
}

// Linux XP2 RVA 0x200cf00
void PurchasePlotContract::Write(Serialization::OStream& stream) const {
    Contract::Write(stream);
    stream << 1u;
    stream << m_purchasePlot;
}

} // namespace GameCore::AI::Control
