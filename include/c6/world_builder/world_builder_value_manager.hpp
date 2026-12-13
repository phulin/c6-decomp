#pragma once

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::ChangedObjectEntry
namespace GameCore::WorldBuilder {
class ChangedObjectEntry {
public:
    // XP2 declaration 0x2d5adc0
    ~ChangedObjectEntry();
private:
    GameCore::Player::ComponentID m_kID;  // offset 0x0
    GameCore::WorldBuilder::ValueChangedList m_kValueEdits;  // offset 0x8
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
    // No separate body
    ChangedObjectEntry(const GameCore::WorldBuilder::ChangedObjectEntry &);
    // No separate body
    GameCore::WorldBuilder::ChangedObjectEntry & operator=(const GameCore::WorldBuilder::ChangedObjectEntry &);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::ChangedObjects
namespace GameCore::WorldBuilder {
class ChangedObjects {
public:
    // XP2 declaration 0x2d5a5e0
    ChangedObjects();
    // XP2 declaration 0x2d5a610
    ~ChangedObjects();
private:
    GameCore::WorldBuilder::ChangedObjectMap m_kEntries;  // offset 0x0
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
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::ValueChangeHandler
namespace GameCore::WorldBuilder {
class ValueChangeHandler {
protected:
    GameCore::WorldBuilder::ChangedObjects * m_pkChangedObjects;  // offset 0x8
    // XP2 declaration 0x2d5ccd0
    virtual bool Validate(const GameCore::Player::ComponentID & kID, const char * pszName);  // virtual slot 0
    // XP2 declaration 0x2d5de60
    virtual bool Validate(const GameCore::Player::ComponentID & kID, uint uiType);  // virtual slot 1
    // XP2 declaration 0x2d757a0
    virtual bool SetOriginal(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry & kEntry);  // virtual slot 2
    // XP2 declaration 0x2d757b0
    virtual bool SetTarget(const GameCore::Player::ComponentID & kID, const GameCore::WorldBuilder::ValueEntry & kEntry);  // virtual slot 3
public:
    // XP2 declaration 0x2d5af20
    ValueChangeHandler(GameCore::WorldBuilder::ChangedObjects * pkChangedObjects);
    // XP2 declaration 0x2d5cce0
    // XP2 declaration 0x2d757c0
    virtual ~ValueChangeHandler();  // virtual slot 0
    // XP2 declaration 0x2d74c70
    virtual GameCore::WorldBuilder::ValueChangedEntry * Add(const GameCore::Player::ComponentID & kID, uint uiType, const char * pszName);  // virtual slot 6
    // XP2 declaration 0x2d74fc0
    virtual void Set(const GameCore::Player::ComponentID & kID, uint uiType, GameCore::WorldBuilder::ValueEntry && kValue);  // virtual slot 7
    // XP2 declaration 0x2d74eb0
    virtual const GameCore::WorldBuilder::ValueEntry & Get(const GameCore::Player::ComponentID & kID, uint uiType, const char * pszName);  // virtual slot 8
    // XP2 declaration 0x2d74ed0
    virtual void Remove(const GameCore::Player::ComponentID & kID, uint uiType, const char * pszName);  // virtual slot 9
    // XP2 declaration 0x2d75050
    virtual GameCore::WorldBuilder::ValueChangedEntry * Add(const GameCore::Player::ComponentID & kID, const char * pszName);  // virtual slot 10
    // XP2 declaration 0x2d75210
    virtual void Set(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry && kValue);  // virtual slot 11
    // XP2 declaration 0x2d75110
    virtual const GameCore::WorldBuilder::ValueEntry & Get(const GameCore::Player::ComponentID & kID, const char * pszName);  // virtual slot 12
    // XP2 declaration 0x2d75140
    virtual void Remove(const GameCore::Player::ComponentID & kID, const char * pszName);  // virtual slot 13
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::ValueChangedEntry
namespace GameCore::WorldBuilder {
class ValueChangedEntry {
public:
    // XP2 declaration 0x2d5ae50
    ~ValueChangedEntry();
private:
    uint m_kType;  // offset 0x0
    GameCore::WorldBuilder::ValueEntry m_kOriginal;  // offset 0x8
    GameCore::WorldBuilder::ValueEntry m_kChanged;  // offset 0x30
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
    // No separate body
    ValueChangedEntry(const GameCore::WorldBuilder::ValueChangedEntry &);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::ValueEntry
namespace GameCore::WorldBuilder {
class ValueEntry {
private:
    String::Basic m_szName;  // offset 0x0
    Data::TypedVariant m_kValue;  // offset 0x8
    bool m_bIsValid;  // offset 0x20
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
    const Data::TypedVariant & GetValue() const;
    // XP2 declaration 0x2d74b00
    void SetValue(Data::TypedVariant && kValue);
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
    // No separate body
    ValueEntry(const GameCore::WorldBuilder::ValueEntry &);
    // No separate body
    GameCore::WorldBuilder::ValueEntry & operator=(const GameCore::WorldBuilder::ValueEntry &);
};
}
#endif // XP2 scaffold
