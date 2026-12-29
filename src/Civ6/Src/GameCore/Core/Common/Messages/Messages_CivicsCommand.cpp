#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CivicsCommand.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/String.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CivicsCommand.inl"

// Linux XP2 RVA 0x2d22180
bool GameCore::Messages::CivicsCommand::GetUnreadiesTurn() const {
    return true;
}

namespace GameCore::Messages {

const char* CivicsCommand::ms_szIntanceName = "CivicsCommand";

// Linux XP2 RVA 0x2d21990
CivicsCommand::CivicsCommand() : BaseMessage(HashValue, GetInstanceName()) {}

// Linux XP2 RVA 0x2d21a00
CivicsCommand::CivicsCommand(GameCore::PlayerTypes ePlayer,
                             CivicsCommandType eCivicsCommand,
                             int iData1, int iData2)
    : BaseMessage(HashValue, GetInstanceName()),
      m_ePlayer(ePlayer), m_eCommand(eCivicsCommand),
      m_iData1(iData1), m_iData2(iData2) {}

// Linux XP2 RVA 0x2d21a90
CivicsCommand::CivicsCommand(
    GameCore::PlayerTypes ePlayer, CivicsCommandType eCivicsCommand,
    const SlotArray& kClear, const SlotValueArray& kAdd)
    : BaseMessage(HashValue, GetInstanceName()),
      m_ePlayer(ePlayer), m_eCommand(eCivicsCommand), m_iData1(-1),
      m_iData2(-1), m_kClear(kClear), m_kAdd(kAdd) {}

// Linux XP2 RVA 0x2d21b20
void CivicsCommand::Execute() const {
    if (static_cast<unsigned int>(m_ePlayer) > 63u) return;

    GameCore::Player::Instance& player =
        GameCore::Context::Globals::EditPlayer(m_ePlayer);
    GameCore::Player::Culture& culture = player.EditCulture();
    bool policyChanged = false;
    switch (m_eCommand) {
    case ENACT_POLICY:
        culture.SlotPolicy(GameCore::PolicyTypes(m_iData1), m_iData2);
        policyChanged = true;
        break;
    case CHANGE_GOVERNMENT:
        culture.SetCurrentGovernment(GameCore::GovernmentTypes(m_iData1));
        break;
    case CLEAR_POLICY_SLOT:
        culture.ClearPolicySlot(m_iData1);
        policyChanged = true;
        break;
    case MULTI_POLICY_CHANGE: {
        GameCore::Reporting::Event::BeginBlock(0xd559f80du);
        auto slot = m_kClear.begin();
        const auto clearEnd = m_kClear.end();
        for (; slot != clearEnd; ++slot) {
            culture.ClearPolicySlot(*slot);
            policyChanged = true;
        }
        auto pair = m_kAdd.begin();
        const auto addEnd = m_kAdd.end();
        for (; pair != addEnd; ++pair) {
            if (culture.SlotPolicy(
                    static_cast<GameCore::PolicyTypes>(
                        static_cast<unsigned int>(pair->id)),
                    pair->index)) {
                policyChanged = true;
            }
        }
        GameCore::Reporting::Event::EndBlock(0xd559f80du);
        GameCore::Reporting::Event::Send(
            0xd559f80du,
            static_cast<int>(m_ePlayer));
        break;
    }
    }

    if (policyChanged) culture.SetPolicyChangeMade(true);
    if (player.IsHuman()) GameCore::Player::Processor::Update(player);
}

// Linux XP2 RVA 0x2d21fb0
static const char* GetCivicsCommandName(CivicsCommand::CivicsCommandType eCommand) {
    switch (eCommand) {
    case CivicsCommand::ENACT_POLICY: return "ENACT_POLICY";
    case CivicsCommand::CHANGE_GOVERNMENT: return "CHANGE_GOVERNMENT";
    case CivicsCommand::CLEAR_POLICY_SLOT: return "CLEAR_POLICY_SLOT";
    case CivicsCommand::MULTI_POLICY_CHANGE: return "MULTI_POLICY_CHANGE";
    default: return "?";
    }
}

// Linux XP2 RVA 0x2d21f50
void CivicsCommand::DebugPrintBody(char* szAddendum, size_t lenAddendum) const {
    Platform::snprintf(szAddendum, lenAddendum,
        "ePlayer=%i, eCivicCommandType=%s (%i), iData1=%i, iData2=%i",
        static_cast<int>(m_ePlayer), GetCivicsCommandName(m_eCommand),
        static_cast<int>(m_eCommand), m_iData1, m_iData2);
}

// Linux XP2 RVA 0x2d21cc0
void CivicsCommand::PutInBufferBody(Serialization::OStream& kStream) const {
    Serialization::EnumToStream(kStream, m_ePlayer);
    Serialization::EnumToStream(kStream, m_eCommand);
    kStream << m_iData1;
    kStream << m_iData2;

    {
        uint count = m_kClear.size();
        kStream << count;
    }
    auto slot = m_kClear.begin();
    const auto clearEnd = m_kClear.end();
    for (; slot != clearEnd; ++slot) {
        int value = *slot;
        kStream << value;
    }

    {
        uint count = m_kAdd.size();
        kStream << count;
    }
    auto pair = m_kAdd.begin();
    const auto addEnd = m_kAdd.end();
    for (; addEnd != pair; ++pair) {
        uint id = pair->id;
        kStream << id;
        kStream << pair->index;
    }
}

// Linux XP2 RVA 0x2d21de0
void CivicsCommand::SetFromBufferBody(Serialization::IStream& kStream) {
    Serialization::EnumFromStream(kStream, m_ePlayer);
    Serialization::EnumFromStream(kStream, m_eCommand);
    kStream >> m_iData1;
    kStream >> m_iData2;

    m_kClear.clear();
    uint count;
    kStream >> count;
    if (count) {
        m_kClear.reserve(count);
        while (count--) {
            int slot;
            kStream >> slot;
            m_kClear.push_back(slot);
        }
    }

    m_kAdd.clear();
    kStream >> count;
    if (count) {
        m_kAdd.reserve(count);
        while (count--) {
            uint id;
            int index;
            kStream >> id;
            kStream >> index;
            GameCore::PlayerCulture::Reflection::SlotValuePair pair(
                GameCore::HashID(id), index);
            m_kAdd.push_back(std::move(pair));
        }
    }
}

} // namespace GameCore::Messages
