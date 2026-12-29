#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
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

#include "Reconstruction/inc/AutoVariableBodies.hpp"

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_DeclareWar.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "au/GameCore/AI/Control/DiplomaticActionContract.cpp.h"

namespace GameCore::AI {
extern DiplomaticActions INDEX_DIPLOACTION_DENOUNCE;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR;
}

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200cf40
DiplomaticActionContract::DiplomaticActionContract()
    : m_enemy("m_enemy", m_syncArchive, static_cast<PlayerTypes>(-1), false),
      m_action("m_action", m_syncArchive, static_cast<DiplomaticActions>(-1), false) {}

// Linux XP2 RVA 0x200d030
GameCore::AI::Control::Handle DiplomaticActionContract::Initialize(GameCore::PlayerTypes player, GameCore::PlayerTypes enemy, GameCore::AI::DiplomaticActions action, GameCore::IDType owner, int priority) {
    m_enemy = enemy;
    m_action = action;
    return InitializeBase(player, owner, priority);
}

// Linux XP2 RVA 0x200d0a0
bool DiplomaticActionContract::Execute(GameCore::AI::Diplomatic& controller) {
    controller.ChangeDealValue(m_action.get(), m_enemy.get(), GetPresentValue());
    return true;
}

// Linux XP2 RVA 0x200d0f0
bool DiplomaticActionContract::Update(const GameCore::AI::Diplomatic& controller) {
    if (m_enemy == static_cast<GameCore::PlayerTypes>(-1)) return false;

    const auto& player = GameCore::Context::Globals::GetPlayer(controller.GetPlayerId());
    if (m_action == GameCore::AI::INDEX_DIPLOACTION_DENOUNCE) {
        if (player.GetDiplomacy().HasDenounced(m_enemy.get()) ||
            player.GetDiplomacy().IsAtWarWith(m_enemy.get())) {
            CompleteContract();
            return true;
        }
        if (controller.WantsToBefriend(m_enemy.get())) FailContract();
        return true;
    }

    if (m_action == GameCore::AI::INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR) {
        if (player.GetDiplomacy().IsAtWarWith(m_enemy.get())) {
            CompleteContract();
            return true;
        }
        if (!player.GetDiplomacy().CanDeclareWarOn(
                m_enemy.get(), GameCore::WarTypes::SURPRISE_WAR, false, false, -1, nullptr) ||
            controller.WantsToBefriend(m_enemy.get())) {
            FailContract();
        }
    }
    return true;
}

// Linux XP2 RVA 0x200d250
bool DiplomaticActionContract::Validate(const GameCore::AI::Diplomatic&) const {
    if (m_enemy == GetPlayer() || m_enemy == static_cast<GameCore::PlayerTypes>(-1)) return false;
    return true;
}

// Linux XP2 RVA 0x200d2a0
void DiplomaticActionContract::Read(Serialization::IStream& stream) {
    Contract::Read(stream);
    unsigned version;
    stream >> version;
    stream >> m_enemy;
    m_action = DiplomaticActions(Serialization::ReadHashToIndexVersioned(
        stream, Definitions::GetDiplomaticActionDefinitions(), version, 2, -1));
    if (version < 2) stream >> m_action;
}

// Linux XP2 RVA 0x200d330
void DiplomaticActionContract::Write(Serialization::OStream& stream) const {
    Contract::Write(stream);
    stream << 2u;
    stream << m_enemy;
    Serialization::WriteIndexToHash(stream, static_cast<unsigned>(m_action.get()), Definitions::GetDiplomaticActionDefinitions());
}

} // namespace GameCore::AI::Control

#include "Reconstruction/inc/AutoVariableBodies.hpp"
