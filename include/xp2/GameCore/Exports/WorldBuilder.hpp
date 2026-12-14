#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IWorldBuilder1.hpp"

namespace xp2::GameCore::Exports {

class WorldBuilder : public GameCore::Interfaces::IWorldBuilder1 {
public:
    // XP2 declaration 0x2c94560
    static void operator delete(void * p);
    // XP2 declaration 0x2c94570
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c94580
    WorldBuilder(GameCore::WorldBuilder::Manager * pkManager);
    // XP2 declaration 0x2c945e0
    ~WorldBuilder();
    // XP2 declaration 0x2c94620
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c94680
    virtual void Destroy();
public:
    // XP2 declaration 0x2c94690
    virtual bool IsActive() const;
    // XP2 declaration 0x2c946a0
    virtual bool IsUnserializing() const;
    // XP2 declaration 0x2c946b0
    virtual bool IsGenerating() const;
    // XP2 declaration 0x2c946c0
    virtual Database::IDatabaseConnection1 * CreateSerializationDatabase(const Types::IOPath * pszPath);
    // XP2 declaration 0x2c946e0
    virtual Database::IDatabaseConnection1 * OpenSerializationDatabase(const Types::IOPath * pszPath);
    // XP2 declaration 0x2c94700
    virtual bool ReadFromSerializationDatabase();
    // XP2 declaration 0x2c94710
    virtual bool WriteToSerializationDatabase();
    // XP2 declaration 0x2c94730
    virtual void CloseSerializationDatabase();
protected:
    // XP2 declaration 0x2c94780
    unsigned int IncrementReference();
    // XP2 declaration 0x2c94790
    unsigned int DecrementReference();
private:
    GameCore::WorldBuilder::Manager * m_pkManager;  // 0x8
    unsigned int m_uiRefCount;  // 0x10
};

} // namespace xp2::GameCore::Exports
