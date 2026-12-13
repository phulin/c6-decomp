#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::WorldBuilder
namespace GameCore::Exports {
class WorldBuilder : public GameCore::Interfaces::IWorldBuilder1 {
public:
    // XP2 declaration 0x2c94580
    WorldBuilder(GameCore::WorldBuilder::Manager * pkManager);
    // XP2 declaration 0x2c945e0
    ~WorldBuilder();
    // XP2 declaration 0x2c94620
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c94690
    virtual bool IsActive() const;  // virtual slot 2
    // XP2 declaration 0x2c946a0
    virtual bool IsUnserializing() const;  // virtual slot 3
    // XP2 declaration 0x2c946b0
    virtual bool IsGenerating() const;  // virtual slot 4
    // XP2 declaration 0x2c946c0
    virtual Database::IDatabaseConnection1 * CreateSerializationDatabase(const Types::IOPath * pszPath);  // virtual slot 5
    // XP2 declaration 0x2c946e0
    virtual Database::IDatabaseConnection1 * OpenSerializationDatabase(const Types::IOPath * pszPath);  // virtual slot 6
    // XP2 declaration 0x2c94700
    virtual bool ReadFromSerializationDatabase();  // virtual slot 7
    // XP2 declaration 0x2c94710
    virtual bool WriteToSerializationDatabase();  // virtual slot 8
    // XP2 declaration 0x2c94730
    virtual void CloseSerializationDatabase();  // virtual slot 9
protected:
    GameCore::WorldBuilder::Manager * m_pkManager;  // offset 0x8
    // XP2 declaration 0x2c94680
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x10
protected:
    // XP2 declaration 0x2c94780
    unsigned int IncrementReference();
    // XP2 declaration 0x2c94790
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c94560
    static void operator delete(void * p);
    // XP2 declaration 0x2c94570
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
