#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::WorldBuilder {

class ValueEntry {
    ::String::Basic m_szName;
    ::Data::TypedVariant m_kValue;
    bool m_bIsValid;
public:
    // XP2 declaration 0x2d749b0
    ValueEntry();
    // XP2 declaration 0x2d749f0
    ValueEntry(GameCore::WorldBuilder::ValueEntry && rhs);
    // XP2 declaration 0x2d74aa0
    ~ValueEntry();
    // XP2 declaration 0x2d66fa0
    const char * GetName() const;
    // XP2 declaration 0x2d74af0
    void SetName(const char * pszName);
    // XP2 declaration 0x2d40330
    const ::Data::TypedVariant & GetValue() const;
    // XP2 declaration 0x2d74b00
    void SetValue(::Data::TypedVariant && kValue);
    // XP2 declaration 0x2d74b20
    void SetValue(const char * pszString);
    // XP2 declaration 0x2d5cc00
    bool IsValid() const;
    // XP2 declaration 0x2d74b60
    void Clear();
    // XP2 declaration 0x2d74b90
    void Copy(const GameCore::WorldBuilder::ValueEntry & kSrc);
    // XP2 declaration 0x2d74a60
    GameCore::WorldBuilder::ValueEntry & operator=(GameCore::WorldBuilder::ValueEntry && rhs);
private:
    ValueEntry(const GameCore::WorldBuilder::ValueEntry &);
    GameCore::WorldBuilder::ValueEntry & operator=(const GameCore::WorldBuilder::ValueEntry &);
};

} // namespace GameCore::WorldBuilder

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::WorldBuilder {

class ValueChangedEntry {
    uint m_kType;
    GameCore::WorldBuilder::ValueEntry m_kOriginal;
    GameCore::WorldBuilder::ValueEntry m_kChanged;
public:
    // XP2 declaration 0x2d74be0
    ValueChangedEntry(uint uiType);
    // XP2 declaration 0x2d74c20
    ValueChangedEntry(GameCore::WorldBuilder::ValueChangedEntry && rhs);
    // XP2 declaration 0x2d66f80
    uint GetType() const;
    // XP2 declaration 0x2d66f90
    const GameCore::WorldBuilder::ValueEntry & GetOriginal() const;
    // XP2 declaration 0x2d75630
    GameCore::WorldBuilder::ValueEntry & EditOriginal();
    // XP2 declaration 0x2d5cbf0
    const GameCore::WorldBuilder::ValueEntry & GetChanged() const;
    // XP2 declaration 0x2d75670
    GameCore::WorldBuilder::ValueEntry & EditChanged();
    // XP2 declaration 0x2d75640
    const GameCore::WorldBuilder::ValueEntry & GetCurrent() const;
private:
    ValueChangedEntry(const GameCore::WorldBuilder::ValueChangedEntry &);
};

} // namespace GameCore::WorldBuilder

namespace GameCore::WorldBuilder { class ValueChangedEntry; }

namespace GameCore::WorldBuilder {

using ValueChangedList = std::list<GameCore::WorldBuilder::ValueChangedEntry, std::allocator<GameCore::WorldBuilder::ValueChangedEntry> >;

} // namespace GameCore::WorldBuilder

namespace GameCore::WorldBuilder { class ValueChangedEntry; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::WorldBuilder {

class ChangedObjectEntry {
    GameCore::Player::ComponentID m_kID;
    GameCore::WorldBuilder::ValueChangedList m_kValueEdits;
public:
    // XP2 declaration 0x2d752a0
    ChangedObjectEntry(GameCore::Player::ComponentID kID);
    // XP2 declaration 0x2d752c0
    ChangedObjectEntry(GameCore::WorldBuilder::ChangedObjectEntry && rhs);
    // XP2 declaration 0x2d75340
    const GameCore::WorldBuilder::ValueChangedEntry * Find(uint uiType) const;
    // XP2 declaration 0x2d75390
    const GameCore::WorldBuilder::ValueChangedEntry * Find(uint uiType, const char * pszName) const;
    // XP2 declaration 0x2d75410
    GameCore::WorldBuilder::ValueChangedEntry * Edit(uint uiType);
    // XP2 declaration 0x2d75460
    GameCore::WorldBuilder::ValueChangedEntry * Edit(uint uiType, const char * pszName);
    // XP2 declaration 0x2d754e0
    GameCore::WorldBuilder::ValueChangedEntry * Add(uint uiType);
    // XP2 declaration 0x2d74df0
    GameCore::WorldBuilder::ValueChangedEntry * Add(uint uiType, const char * pszName);
    // XP2 declaration 0x2d75310
    GameCore::WorldBuilder::ChangedObjectEntry & operator=(GameCore::WorldBuilder::ChangedObjectEntry && rhs);
    // XP2 declaration 0x2d66f70
    const GameCore::WorldBuilder::ValueChangedList & GetEntries() const;
private:
    ChangedObjectEntry(const GameCore::WorldBuilder::ChangedObjectEntry &);
    GameCore::WorldBuilder::ChangedObjectEntry & operator=(const GameCore::WorldBuilder::ChangedObjectEntry &);
};

} // namespace GameCore::WorldBuilder

#include "Reconstruction/inc/MSVC2012.hpp"

namespace GameCore::WorldBuilder { class ChangedObjectEntry; }

namespace GameCore::WorldBuilder {

using ChangedObjectMap = std::MSVC2012::unordered_map<std::uint64_t, GameCore::WorldBuilder::ChangedObjectEntry, std::MSVC2012::hash<std::uint64_t>, std::equal_to<std::uint64_t>, std::allocator<std::pair<const std::uint64_t, GameCore::WorldBuilder::ChangedObjectEntry> > >;

} // namespace GameCore::WorldBuilder

namespace GameCore::Player { class ComponentID; }
namespace GameCore::WorldBuilder { class ChangedObjectEntry; }

namespace GameCore::WorldBuilder {

class ChangedObjects {
    GameCore::WorldBuilder::ChangedObjectMap m_kEntries;
public:
    // XP2 declaration 0x2d75550
    const GameCore::WorldBuilder::ChangedObjectEntry * Find(GameCore::Player::ComponentID kID) const;
    // XP2 declaration 0x2d75590
    GameCore::WorldBuilder::ChangedObjectEntry * Edit(GameCore::Player::ComponentID kID);
    // XP2 declaration 0x2d74d20
    GameCore::WorldBuilder::ChangedObjectEntry * Add(GameCore::Player::ComponentID kID);
    // XP2 declaration 0x2d755d0
    void Remove(GameCore::Player::ComponentID kID);
    // XP2 declaration 0x2d75620
    void Clear();
};

} // namespace GameCore::WorldBuilder

namespace GameCore::Player { class ComponentID; }
namespace GameCore::WorldBuilder { class ChangedObjects; }
namespace GameCore::WorldBuilder { class ValueChangedEntry; }
namespace GameCore::WorldBuilder { class ValueEntry; }

namespace GameCore::WorldBuilder {

class ValueChangeHandler {
protected:
    GameCore::WorldBuilder::ChangedObjects * m_pkChangedObjects;
    // XP2 declaration 0x2d5ccd0
    virtual bool Validate(const GameCore::Player::ComponentID & kID, const char * pszName);
    // XP2 declaration 0x2d5de60
    virtual bool Validate(const GameCore::Player::ComponentID & kID, uint uiType);
    // XP2 declaration 0x2d757a0
    virtual bool SetOriginal(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry & kEntry);
    // XP2 declaration 0x2d757b0
    virtual bool SetTarget(const GameCore::Player::ComponentID & kID, const GameCore::WorldBuilder::ValueEntry & kEntry);
public:
    // XP2 declaration 0x2d5af20
    ValueChangeHandler(GameCore::WorldBuilder::ChangedObjects * pkChangedObjects);
    // XP2 declaration 0x2d5cce0
    // XP2 declaration 0x2d757c0
    virtual ~ValueChangeHandler() = default;
    // XP2 declaration 0x2d74c70
    virtual GameCore::WorldBuilder::ValueChangedEntry * Add(const GameCore::Player::ComponentID & kID, uint uiType, const char * pszName);
    // XP2 declaration 0x2d74fc0
    virtual void Set(const GameCore::Player::ComponentID & kID, uint uiType, GameCore::WorldBuilder::ValueEntry && kValue);
    // XP2 declaration 0x2d74eb0
    virtual const GameCore::WorldBuilder::ValueEntry & Get(const GameCore::Player::ComponentID & kID, uint uiType, const char * pszName);
    // XP2 declaration 0x2d74ed0
    virtual void Remove(const GameCore::Player::ComponentID & kID, uint uiType, const char * pszName);
    // XP2 declaration 0x2d75050
    virtual GameCore::WorldBuilder::ValueChangedEntry * Add(const GameCore::Player::ComponentID & kID, const char * pszName);
    // XP2 declaration 0x2d75210
    virtual void Set(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry && kValue);
    // XP2 declaration 0x2d75110
    virtual const GameCore::WorldBuilder::ValueEntry & Get(const GameCore::Player::ComponentID & kID, const char * pszName);
    // XP2 declaration 0x2d75140
    virtual void Remove(const GameCore::Player::ComponentID & kID, const char * pszName);
};

// Linux XP2 RVA 0x2d40330
inline const Data::TypedVariant& ValueEntry::GetValue() const { return m_kValue; }

// Linux XP2 RVA 0x2d5cc00
inline bool ValueEntry::IsValid() const { return m_bIsValid; }

// Linux XP2 RVA 0x2d66fa0
inline const char* ValueEntry::GetName() const { return m_szName.c_str(); }

inline ValueEntry::ValueEntry(ValueEntry&& rhs) : m_bIsValid(rhs.m_bIsValid) {
    m_szName = std::move(rhs.m_szName);
    m_kValue = std::move(rhs.m_kValue);
    rhs.m_bIsValid = false;
}
}
namespace GameCore::WorldBuilder {
inline ValueEntry& ValueEntry::operator=(ValueEntry&& rhs) {
    m_bIsValid = rhs.m_bIsValid;
    m_szName = std::move(rhs.m_szName);
    m_kValue = std::move(rhs.m_kValue);
    rhs.m_bIsValid = false;
    return *this;
}
}

namespace GameCore::WorldBuilder {

// Linux XP2 RVA 0x2d75630
inline ValueEntry& ValueChangedEntry::EditOriginal() { return m_kOriginal; }

// Linux XP2 RVA 0x2d75640
inline const ValueEntry& ValueChangedEntry::GetCurrent() const { return m_kChanged.IsValid() ? m_kChanged : m_kOriginal; }

// Linux XP2 RVA 0x2d75670
inline ValueEntry& ValueChangedEntry::EditChanged() { return m_kChanged; }

// Linux XP2 RVA 0x2d5cbf0
inline const ValueEntry& ValueChangedEntry::GetChanged() const { return m_kChanged; }

// Linux XP2 RVA 0x2d66f80
inline uint ValueChangedEntry::GetType() const { return m_kType; }

// Linux XP2 RVA 0x2d66f90
inline const ValueEntry& ValueChangedEntry::GetOriginal() const { return m_kOriginal; }

inline ValueChangedEntry::ValueChangedEntry(uint uiType) : m_kType(uiType) {}
}

namespace GameCore::WorldBuilder {

// Linux XP2 RVA 0x2d66f70
inline const ValueChangedList& ChangedObjectEntry::GetEntries() const { return m_kValueEdits; }

// Linux XP2 RVA 0x2d757a0
inline bool ValueChangeHandler::SetOriginal(const GameCore::Player::ComponentID&, ValueEntry&) { return true; }

// Linux XP2 RVA 0x2d757b0
inline bool ValueChangeHandler::SetTarget(const GameCore::Player::ComponentID&, const ValueEntry&) { return true; }

// Linux XP2 RVA 0x2d5af20
inline ValueChangeHandler::ValueChangeHandler(ChangedObjects* pkChangedObjects) : m_pkChangedObjects(pkChangedObjects) {}

// Linux XP2 RVA 0x2d5ccd0
inline bool ValueChangeHandler::Validate(const GameCore::Player::ComponentID&, const char*) { return true; }

// Linux XP2 RVA 0x2d5de60
inline bool ValueChangeHandler::Validate(const GameCore::Player::ComponentID&, uint) { return true; }

} // namespace GameCore::WorldBuilder

#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "WIP/ASL.Shared/Public/Emu/MSVC/ASL.MSVCXhash2012.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_set"
namespace GameCore::WorldBuilder {
inline ChangedObjectEntry& ChangedObjectEntry::operator=(ChangedObjectEntry&& rhs) {
    m_kID = rhs.m_kID;
    m_kValueEdits = std::move(rhs.m_kValueEdits);
    return *this;
}
}
namespace GameCore::WorldBuilder {
inline ChangedObjectEntry::ChangedObjectEntry(GameCore::Player::ComponentID kID) : m_kID(kID) {}
}
namespace GameCore::WorldBuilder {
inline const ValueChangedEntry* ChangedObjectEntry::Find(uint uiType, const char* pszName) const {
    if (pszName) {
        for (auto& entry : m_kValueEdits) {
            if (entry.GetType() == uiType && Platform::strcmp(entry.GetOriginal().GetName(), pszName) == 0) return &entry;
        }
    }
    return nullptr;
}
}
namespace GameCore::WorldBuilder {
inline ValueChangedEntry* ChangedObjectEntry::Edit(uint uiType) {
    for (auto& entry : m_kValueEdits) {
        if (entry.GetType() == uiType) return &entry;
    }
    return nullptr;
}
}
