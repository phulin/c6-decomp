#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Reconstruction/inc/GameCore/Rules/Placement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/ExpelOptions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/Functions.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/ExpelOptions.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace GameCore::Rules {

const uint CurrentVersion = 1;

static Manager* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bec250
// Linux XP2 RVA 0x2bec2a0
Manager::~Manager() { Uninitialize(); }

// Linux XP2 RVA 0x2bec2c0
void Manager::Initialize() {
    CreateRules();
    InitializeRules();
}

// Linux XP2 RVA 0x2bec2e0
void Manager::Uninitialize() { UninitializeRules(); }

// Linux XP2 RVA 0x2bec2f0
void Manager::CreateRules() {
    for (auto& entry : m_kRegistry) entry.m_pkRule = entry.m_kCreator();
}

// Linux XP2 RVA 0x2bec330
void Manager::InitializeRules() {
    for (auto& entry : m_kRegistry)
        if (entry.m_pkRule) entry.m_pkRule->Initialize();
}

// Linux XP2 RVA 0x2bec370
void Manager::InitializePostLoad() {
    for (auto& entry : m_kRegistry)
        if (entry.m_pkRule) entry.m_pkRule->InitializePostLoad();
}

// Linux XP2 RVA 0x2bec3b0
void Manager::UninitializeRules() {
    for (auto& entry : m_kRegistry)
        if (entry.m_pkRule) entry.m_pkRule->Uninitialize();
    m_kRegistry.clear();
}

// Linux XP2 RVA 0x2bec430
IInstance* Manager::GetRules(uint id) {
    for (auto& entry : m_kRegistry)
        if (entry.m_uiID == id) return entry.m_pkRule;
    return nullptr;
}

// Linux XP2 RVA 0x2bec460
void Manager::Read(::Serialization::IStream& stream) {
    uint version;
    stream >> version;
    if (version == 1) {
        uint count;
        stream >> count;
        uint id;
        stream >> id;
        if (id == Placement::Get().GetID()) Placement::Get().Read(stream);
    } else {
        uint id;
        do {
            stream >> id;
            if (auto* rule = GetRules(id)) rule->Read(stream);
        } while (id != 0);
    }
}

// Linux XP2 RVA 0x2bec510
void Manager::Write(::Serialization::OStream& stream) {
    stream << CurrentVersion;
    stream << 1u;
    Placement::Get().Write(stream);
}

// Linux XP2 RVA 0x2bec560
void Manager::Register(const char* name, CreateRuleFunc creator) {
    if (name) {
        const uint id = Utilities::MakeHash(name);
        auto entry = m_kRegistry.begin();
        while (entry != m_kRegistry.end()) {
            if (entry->m_uiID == id) {
                entry->m_uiID = id;
                entry->m_szID = name;
                entry->m_kCreator = creator;
                return;
            }
            ++entry;
        }
        Entry entryForNewRule;
        entryForNewRule.m_kCreator = creator;
        entryForNewRule.m_uiID = id;
        entryForNewRule.m_szID = name;
        m_kRegistry.push_back(std::move(entryForNewRule));
    }
}

// Linux XP2 RVA 0x2bec650
void Manager::Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            C6_SRC_CORE_COMMON("Rules_Manager.cpp"),
            0xcf, 51, 0) Manager;
    }
}

// Linux XP2 RVA 0x2bec6a0
Manager& Manager::Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bec6b0
void Manager::Set(Manager* instance) {
    if (ms_pkInstance == instance) return;
    delete ms_pkInstance;
    ms_pkInstance = instance;
}

// Linux XP2 RVA 0x2bec7e0
Manager::Entry::Entry() : m_pkRule(nullptr), m_uiID(0) {}

} // namespace GameCore::Rules
