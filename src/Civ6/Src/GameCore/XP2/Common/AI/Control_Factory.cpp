#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/ASL.MSVCXhash2012.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_set"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x201c9a0
Factory::Factory() {
    Initialize();
}

// Linux XP2 RVA 0x201c9b0
void Factory::Initialize() {
    m_currentContractId = 1;
}

// Linux XP2 RVA 0x201c9c0
GameCore::AI::Control::Handle Factory::CreateContract(GameCore::AI::Control::ContractType contractType) {
    Handle result;
    result.Subscribe(CreateRawContract(contractType));
    return result;
}

// Linux XP2 RVA 0x201ca10
Contract * Factory::CreateRawContract(ContractType contractType) {
    Contract * contract;
    switch (contractType) {
    case ContractType::CreateUnit:
        contract = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.cpp",
            105, 51, 0) UnitRequestContract();
        break;
    case ContractType::ResearchCivic:
        contract = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.cpp",
            111, 51, 0) CivicResearchContract();
        break;
    case ContractType::PurchasePlot:
        contract = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.cpp",
            114, 51, 0) PurchasePlotContract();
        break;
    case ContractType::DiplomaticAction:
        contract = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.cpp",
            117, 51, 0) DiplomaticActionContract();
        break;
    case ContractType::ResearchTech:
        contract = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.cpp",
            108, 51, 0) TechResearchContract();
        break;
    default:
        return nullptr;
    }

    if (!contract) return nullptr;
    contract->m_contractType = contractType;
    contract->m_id = m_currentContractId++;
    return contract;
}

// Linux XP2 RVA 0x201cc00
::FAutoArchive * Factory::CreateContract(::FAutoArchiveHeader & archiveHeader,
                                         Serialization::IStream & archiveData) {
    GameCore::Player::ComponentID contractId(archiveHeader.GetID());
    GameCore::Player::Instance & kPlayer =
        GameCore::Context::Globals::GetPlayer(contractId.GetPlayer());
    GameCore::Game::Instance * game = GameCore::Context::Globals::GetGame();
    GameCore::AI::GlobalAi & globalAi = game->GetGlobalAi();
    Factory & factory = globalAi.GetControlFactory();
    Contract * contract = factory.CreateRawContract(static_cast<ContractType>(contractId.GetID() >> 16));
    if (contract) {
        contract->GetAutoArchive().load(archiveData);
        kPlayer.GetAiControlManager().DirectlyAddContract(contract);
        return &contract->GetAutoArchive();
    }
    return nullptr;
}

// Linux XP2 RVA 0x201ccb0
bool Factory::DestroyContract(::FAutoArchiveHeader & destroyArchive) {
    GameCore::Player::ComponentID contractComponentId(destroyArchive.GetID());
    GameCore::Player::Instance & kPlayer =
        GameCore::Context::Globals::GetPlayer(contractComponentId.GetPlayer());
    GameCore::IDType contractId = contractComponentId.GetID() & 0xffff;
    Contract * contract = kPlayer.GetAiControlManager().FindContract(contractId);
    if (contract) delete contract;
    return true;
}

} // namespace GameCore::AI::Control

// Linux XP2 RVA 0x201c900
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Control::Factory & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

namespace Serialization {

// Linux XP2 RVA 0x201c890
OStream& operator<<(OStream& stream, const GameCore::AI::Control::Factory& value) {
    const int version = 1;
    stream << version;
    stream << value.m_currentContractId;
    return stream;
}

// Linux XP2 RVA 0x201c8d0
IStream& operator>>(IStream& stream, GameCore::AI::Control::Factory& value) {
    int version;
    stream >> version;
    stream >> value.m_currentContractId;
    return stream;
}

} // namespace Serialization

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x201c950
AutoVariableString Factory::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("Factory: %d", m_currentContractId);
    return text;
}

} // namespace GameCore::AI::Control
