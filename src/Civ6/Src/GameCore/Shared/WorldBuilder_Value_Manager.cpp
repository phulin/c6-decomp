#include "CivTech/Libs/Platform/Common/Platform_String.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/ASL.MSVCXhash2012.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_set"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"

#include <utility>

namespace GameCore::WorldBuilder {

static ValueEntry ms_kEmptyValueEntry;

// Linux XP2 RVA 0x2d749b0
ValueEntry::ValueEntry() : m_bIsValid(false) {}

// Linux XP2 RVA 0x2d74aa0
ValueEntry::~ValueEntry() { Data::TypedVariantManager::GetDefault().DestroyVariant(m_kValue); }

// Linux XP2 RVA 0x2d74af0
void ValueEntry::SetName(const char* pszName) {
    if (pszName)
        m_szName = pszName;
    else
        m_szName.Empty();
}

// Linux XP2 RVA 0x2d74b00
void ValueEntry::SetValue(Data::TypedVariant&& kValue) {
    m_kValue = std::move(kValue);
    m_bIsValid = true;
}

// Linux XP2 RVA 0x2d74b20
void ValueEntry::SetValue(const char* pszString) {
    Data::TypedVariantManager::GetDefault().DestroyVariant(m_kValue);
    Data::TypedVariantManager::GetDefault().CreateVariant(m_kValue, pszString);
    m_bIsValid = true;
}

// Linux XP2 RVA 0x2d74b60
void ValueEntry::Clear() {
    Data::TypedVariantManager::GetDefault().DestroyVariant(m_kValue);
    m_szName.Empty();
    m_bIsValid = false;
}

// Linux XP2 RVA 0x2d74b90
void ValueEntry::Copy(const ValueEntry& kSrc) {
    Clear();
    if (kSrc.IsValid()) {
        Data::TypedVariantManager::GetDefault().CreateVariant(m_kValue, kSrc.m_kValue);
        m_szName = kSrc.GetName();
        m_bIsValid = true;
    }
}

// Linux XP2 RVA 0x2d74c20
ValueChangedEntry::ValueChangedEntry(ValueChangedEntry&& rhs)
    : m_kType(rhs.m_kType), m_kOriginal(std::move(rhs.m_kOriginal)), m_kChanged(std::move(rhs.m_kChanged)) {}

// Linux XP2 RVA 0x2d74c70
ValueChangedEntry* ValueChangeHandler::Add(const GameCore::Player::ComponentID& kID, uint uiType, const char* pszName) {
    if (m_pkChangedObjects && Validate(kID, uiType)) {
        if (ChangedObjectEntry* object = m_pkChangedObjects->Add(kID)) {
            if (ValueChangedEntry* entry = object->Add(uiType, pszName)) {
                if (!entry->GetOriginal().IsValid()) SetOriginal(kID, entry->EditOriginal());
                return entry;
            }
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2d74d20
ChangedObjectEntry* ChangedObjects::Add(GameCore::Player::ComponentID kID) {
    ChangedObjectEntry* entry = Edit(kID);
    if (!entry) {
        const auto result = m_kEntries.insert(ChangedObjectMap::value_type(kID.GetBits(), ChangedObjectEntry(kID)));
        if (result.second) entry = &result.first->second;
    }
    return entry;
}

// Linux XP2 RVA 0x2d74df0
ValueChangedEntry* ChangedObjectEntry::Add(uint uiType, const char* pszName) {
    if (pszName) {
        ValueChangedEntry* entry = Edit(uiType, pszName);
        if (!entry) {
            m_kValueEdits.push_back(ValueChangedEntry(uiType));
            entry = &m_kValueEdits.back();
            entry->EditOriginal().SetName(pszName);
            entry->EditChanged().SetName(pszName);
        }
        return entry;
    }
    return Add(uiType);
}

// Linux XP2 RVA 0x2d74eb0
const ValueEntry& ValueChangeHandler::Get(const GameCore::Player::ComponentID& kID, uint uiType, const char* pszName) {
    const ValueChangedEntry* entry = Add(kID, uiType, pszName);
    return entry ? entry->GetCurrent() : ms_kEmptyValueEntry;
}

// Linux XP2 RVA 0x2d74ed0
void ValueChangeHandler::Remove(const GameCore::Player::ComponentID& kID, uint uiType, const char* pszName) {
    if (Manager::GetInstance().IsActive()) {
        ValueChangedEntry* entry = Add(kID, uiType, pszName);
        if (entry && entry->GetChanged().IsValid() && entry->GetOriginal().IsValid()) {
            ValueEntry original;
            original.Copy(entry->GetOriginal());
            Set(kID, uiType, std::move(original));
            entry->EditChanged().Clear();
        }
    }
}

// Linux XP2 RVA 0x2d74fc0
void ValueChangeHandler::Set(const GameCore::Player::ComponentID& kID, uint uiType, ValueEntry&& kValue) {
    if (Validate(kID, uiType)) {
        ValueChangedEntry* entry = nullptr;
        if (Manager::GetInstance().IsActive()) entry = Add(kID, uiType, kValue.GetName());
        SetTarget(kID, kValue);
        if (entry) entry->EditChanged() = std::move(kValue);
    }
}

// Linux XP2 RVA 0x2d75050
ValueChangedEntry* ValueChangeHandler::Add(const GameCore::Player::ComponentID& kID, const char* pszName) {
    if (m_pkChangedObjects && Validate(kID, pszName)) {
        if (ChangedObjectEntry* object = m_pkChangedObjects->Add(kID)) {
            if (ValueChangedEntry* entry = object->Add(kID.GetID(), pszName)) {
                if (!entry->GetOriginal().IsValid()) SetOriginal(kID, entry->EditOriginal());
                return entry;
            }
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2d75110
const ValueEntry& ValueChangeHandler::Get(const GameCore::Player::ComponentID& kID, const char* pszName) {
    const ValueChangedEntry* entry = Add(kID, static_cast<const char*>(nullptr));
    return entry ? entry->GetCurrent() : ms_kEmptyValueEntry;
}

// Linux XP2 RVA 0x2d75140
void ValueChangeHandler::Remove(const GameCore::Player::ComponentID& kID, const char* pszName) {
    if (Manager::GetInstance().IsActive()) {
        ValueChangedEntry* entry = Add(kID, pszName);
        if (entry && entry->GetChanged().IsValid() && entry->GetOriginal().IsValid()) {
            ValueEntry original;
            original.Copy(entry->GetOriginal());
            Set(kID, std::move(original));
            entry->EditChanged().Clear();
        }
    }
}

// Linux XP2 RVA 0x2d75210
void ValueChangeHandler::Set(const GameCore::Player::ComponentID& kID, ValueEntry&& kValue) {
    if (Validate(kID, static_cast<const char*>(nullptr))) {
        ValueChangedEntry* entry = nullptr;
        if (Manager::GetInstance().IsActive()) entry = Add(kID, kValue.GetName());
        SetTarget(kID, kValue);
        if (entry) entry->EditChanged() = std::move(kValue);
    }
}

// Linux XP2 RVA 0x2d752c0
ChangedObjectEntry::ChangedObjectEntry(ChangedObjectEntry&& rhs) : m_kID(rhs.m_kID), m_kValueEdits(std::move(rhs.m_kValueEdits)) {}

// Linux XP2 RVA 0x2d75340
const ValueChangedEntry* ChangedObjectEntry::Find(uint uiType) const {
    for (auto& entry : m_kValueEdits) {
        if (entry.GetType() == uiType) return &entry;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2d75460
ValueChangedEntry* ChangedObjectEntry::Edit(uint uiType, const char* pszName) {
    if (pszName) {
        for (auto& entry : m_kValueEdits) {
            if (entry.GetType() == uiType && Platform::strcmp(entry.GetOriginal().GetName(), pszName) == 0) return &entry;
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2d754e0
ValueChangedEntry* ChangedObjectEntry::Add(uint uiType) {
    ValueChangedEntry* entry = Edit(uiType);
    if (!entry) {
        m_kValueEdits.push_back(ValueChangedEntry(uiType));
        entry = &m_kValueEdits.back();
    }
    return entry;
}

// Linux XP2 RVA 0x2d75550
const ChangedObjectEntry* ChangedObjects::Find(GameCore::Player::ComponentID kID) const {
    const auto it = m_kEntries.find(kID.GetBits());
    if (it != m_kEntries.end()) return &it->second;
    return nullptr;
}

// Linux XP2 RVA 0x2d75620
void ChangedObjects::Clear() { m_kEntries.clear(); }

// Linux XP2 RVA 0x2d75590
ChangedObjectEntry* ChangedObjects::Edit(GameCore::Player::ComponentID kID) {
    const auto it = m_kEntries.find(kID.GetBits());
    return it == m_kEntries.end() ? nullptr : &it->second;
}

// Linux XP2 RVA 0x2d755d0
void ChangedObjects::Remove(GameCore::Player::ComponentID kID) {
    const auto it = m_kEntries.find(kID.GetBits());
    if (it != m_kEntries.end()) m_kEntries.erase(it);
}

ValueEntry::ValueEntry(ValueEntry&& rhs) : m_bIsValid(rhs.m_bIsValid) {
    m_szName = std::move(rhs.m_szName);
    m_kValue = std::move(rhs.m_kValue);
    rhs.m_bIsValid = false;
}

ValueEntry& ValueEntry::operator=(ValueEntry&& rhs) {
    m_bIsValid = rhs.m_bIsValid;
    m_szName = std::move(rhs.m_szName);
    m_kValue = std::move(rhs.m_kValue);
    rhs.m_bIsValid = false;
    return *this;
}

ValueChangedEntry::ValueChangedEntry(uint uiType) : m_kType(uiType) {}

ChangedObjectEntry& ChangedObjectEntry::operator=(ChangedObjectEntry&& rhs) {
    m_kID = rhs.m_kID;
    m_kValueEdits = std::move(rhs.m_kValueEdits);
    return *this;
}

ChangedObjectEntry::ChangedObjectEntry(GameCore::Player::ComponentID kID) : m_kID(kID) {}

const ValueChangedEntry* ChangedObjectEntry::Find(uint uiType, const char* pszName) const {
    if (pszName) {
        for (auto& entry : m_kValueEdits) {
            if (entry.GetType() == uiType && Platform::strcmp(entry.GetOriginal().GetName(), pszName) == 0) return &entry;
        }
    }
    return nullptr;
}

ValueChangedEntry* ChangedObjectEntry::Edit(uint uiType) {
    for (auto& entry : m_kValueEdits) {
        if (entry.GetType() == uiType) return &entry;
    }
    return nullptr;
}

} // namespace GameCore::WorldBuilder
