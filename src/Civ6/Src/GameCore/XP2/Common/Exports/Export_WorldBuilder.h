#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseConnection1; }
namespace GameCore::WorldBuilder { class Manager; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IWorldBuilder.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Types/Types_IOPath.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class WorldBuilder : public GameCore::Interfaces::IWorldBuilder1 {
protected:
    GameCore::WorldBuilder::Manager * m_pkManager;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c94580
    WorldBuilder(GameCore::WorldBuilder::Manager * pkManager);
    // XP2 declaration 0x2c945e0
    ~WorldBuilder();
    // XP2 declaration 0x2c94620
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c94690
    virtual bool IsActive() const;
    // XP2 declaration 0x2c946a0
    virtual bool IsUnserializing() const;
    // XP2 declaration 0x2c946b0
    virtual bool IsGenerating() const;
    // XP2 declaration 0x2c946c0
    virtual ::Database::IDatabaseConnection1 * CreateSerializationDatabase(const ::Types::IOPath * pszPath);
    // XP2 declaration 0x2c946e0
    virtual ::Database::IDatabaseConnection1 * OpenSerializationDatabase(const ::Types::IOPath * pszPath);
    // XP2 declaration 0x2c94700
    virtual bool ReadFromSerializationDatabase();
    // XP2 declaration 0x2c94710
    virtual bool WriteToSerializationDatabase();
    // XP2 declaration 0x2c94730
    virtual void CloseSerializationDatabase();
protected:
    // XP2 declaration 0x2c94680
    virtual void Destroy();
    // XP2 declaration 0x2c94780
    unsigned int IncrementReference();
    // XP2 declaration 0x2c94790
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c94560
    static void operator delete(void * p);
    // XP2 declaration 0x2c94570
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/Shared/WorldBuilder_SerializationDatabase.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
namespace GameCore::Exports {
inline void WorldBuilder::operator delete(void* p) { Context::Free(p); }
}
namespace GameCore::Exports {
inline ::Database::IDatabaseConnection1 * WorldBuilder::CreateSerializationDatabase(const ::Types::IOPath * pszPath) {
    GameCore::WorldBuilder::SerializationDatabase::ErrorCode errorCode;
    return m_pkManager->CreateSerializationDatabase(pszPath, &errorCode);
}
}
namespace GameCore::Exports {
inline ::Database::IDatabaseConnection1 * WorldBuilder::OpenSerializationDatabase(const ::Types::IOPath * pszPath) {
    GameCore::WorldBuilder::SerializationDatabase::ErrorCode errorCode;
    return m_pkManager->OpenSerializationDatabase(pszPath, &errorCode);
}
}
namespace GameCore::Exports {
inline unsigned int WorldBuilder::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline WorldBuilder::~WorldBuilder() = default;
}
