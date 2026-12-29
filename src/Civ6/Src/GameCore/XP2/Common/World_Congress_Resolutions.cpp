#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Reconstruction/src/GameCore/Congress/TargetStreams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "au/GameCore/Congress/ResolutionReligionTarget.cpp.h"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c58b20
const char * ResolutionReligionTarget::GetResolutionTypeString() const { return "ReligionType"; }

// Linux XP2 RVA 0x2c58b30
::String::Basic ResolutionReligionTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetReligionDefinitions().Find(static_cast<uint>(m_religion));
    if (row) return String::Basic(row->GetReligionType());
    return String::Basic();
}

// Linux XP2 RVA 0x2c58b80
::String::Basic ResolutionReligionTarget::GetTargetStringForUI() const {
    const auto* religion = Game::Religion::Get().GetReligion(m_religion);
    if (religion) return religion->GetName();
    return String::Basic();
}

// Linux XP2 RVA 0x2c58bc0
void ResolutionReligionTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Game::Religion::Get().GetReligions();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(option.m_eReligion);
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<ReligionTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c58ca0
void ResolutionReligionTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Game::Religion::Get();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* religion = definitions.GetReligion(value))
            output.push_back(religion->GetName());
    }
}

// Linux XP2 RVA 0x2c58d60
void ResolutionReligionTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Game::Religion::Get();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* religion = definitions.GetReligion(value))
            output.push_back(religion->GetName());
    }
}

// Linux XP2 RVA 0x2c58e20
void ResolutionReligionTarget::SetFinalTarget(uint eCollectionIndex) {
    m_religion = static_cast<ReligionTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c58e30
void ResolutionReligionTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c58e70
void ResolutionReligionTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetReligionDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetReligionTypeHash());
    }
}

// Linux XP2 RVA 0x2c58f10
void ResolutionReligionTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetReligionDefinitions();
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<ReligionTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c58fd0
void ResolutionReligionTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Game::Religion::Get();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX) output[i].Empty();
        else if (const auto* row = definitions.GetReligion(m_chosenTargets[i])) output[i] = row->GetName().c_str();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c590c0
int ResolutionReligionTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetReligionDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c59130
::Serialization::OStream& ResolutionReligionTarget::Write(::Serialization::OStream& saveTo) const {
    saveTo << 2;
    saveTo << m_religion;
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c59190
::Serialization::IStream& ResolutionReligionTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    loadFrom >> m_religion;
    loadFrom >> m_possibleTargets;
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 2, m_chosenTargets);
    return loadFrom;
}

} // namespace GameCore::Congress

#include "Reconstruction/src/GameCore/Congress/TargetStreams.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "au/GameCore/Congress/ResolutionResourceTarget.cpp.h"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c591f0
const char * ResolutionResourceTarget::GetResolutionTypeString() const { return "ResourceType"; }

// Linux XP2 RVA 0x2c59200
::String::Basic ResolutionResourceTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetResourceDefinitions().Find(static_cast<uint>(m_resource));
    if (row) return String::Basic(row->GetResourceType());
    return String::Basic();
}

// Linux XP2 RVA 0x2c59250
::String::Basic ResolutionResourceTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetResourceDefinitions().Find(static_cast<uint>(m_resource));
    if (row) return String::Basic(row->GetName());
    return String::Basic();
}

// Linux XP2 RVA 0x2c592a0
void ResolutionResourceTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetResourceDefinitions();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(static_cast<ResourceTypes>(option->GetCollectionIndex()));
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<ResourceTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c593b0
void ResolutionResourceTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetResourceDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c59470
void ResolutionResourceTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetResourceDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c59530
void ResolutionResourceTarget::SetFinalTarget(uint eCollectionIndex) {
    m_resource = static_cast<ResourceTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c59540
void ResolutionResourceTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c59580
void ResolutionResourceTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetResourceDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetResourceTypeHash());
    }
}

// Linux XP2 RVA 0x2c59620
void ResolutionResourceTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetResourceDefinitions();
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<ResourceTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c596e0
void ResolutionResourceTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetResourceDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX) output[i].Empty();
        else if (const auto* row = definitions.At(static_cast<uint>(m_chosenTargets[i]))) output[i] = row->GetName();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c59790
int ResolutionResourceTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetResourceDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c59800
::Serialization::OStream& ResolutionResourceTarget::Write(::Serialization::OStream& saveTo) const {
    saveTo << 2;
    saveTo << m_resource;
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c59860
::Serialization::IStream& ResolutionResourceTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    loadFrom >> m_resource;
    loadFrom >> m_possibleTargets;
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 2, m_chosenTargets);
    return loadFrom;
}

} // namespace GameCore::Congress
