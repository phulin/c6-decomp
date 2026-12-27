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
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "au/GameCore/AI/Control/PurchasePlotContract.cpp.h"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200cd80
PurchasePlotContract::PurchasePlotContract()
    : m_purchasePlot("m_purchasePlot", m_syncArchive) {}

// Linux XP2 RVA 0x200ce00
GameCore::AI::Control::Handle PurchasePlotContract::Initialize(const GameCore::PlotCoord & location, GameCore::PlayerTypes player, GameCore::IDType owner, int priority) {
    m_purchasePlot = location;
    return InitializeBase(player, owner, priority);
}

// Linux XP2 RVA 0x200ce50
bool PurchasePlotContract::Execute(GameCore::AI::Economic & controller) {
    return controller.TryPurchasePlot(m_purchasePlot.get());
}

// Linux XP2 RVA 0x200ce70
bool PurchasePlotContract::Update(const GameCore::AI::Economic & controller) {
    const GameCore::Map::Plot::Instance *const & plot =
        GameCore::Context::Globals::GetMap()->GetPlot(m_purchasePlot.get());
    return plot->GetOwner() == GameCore::PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x200cea0
bool PurchasePlotContract::Validate(const GameCore::AI::Economic & controller) const {
    return controller.CanPurchasePlot(m_purchasePlot.get());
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

#include "AutoVariableBodies.hpp"
