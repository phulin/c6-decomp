#pragma once

#include <new>

namespace Database {

// Only the database interface methods called by the definition resolvers.
class IDatabaseUnknown {
public:
    virtual void Destroy() = 0;

    // Linux XP2 RVA 0x2082db0
    static void operator delete(IDatabaseUnknown* object, std::destroying_delete_t) noexcept {
        if (object) object->Destroy();
    }
};

inline constexpr int Null = 5;

class IDatabaseQuery1 : public IDatabaseUnknown {
public:
    virtual bool Step() = 0;
    virtual bool Reset() = 0;
    virtual bool Bind(int parameter, const char* value, bool copy) = 0;
    virtual bool Bind(int parameter, int value) = 0;
    virtual int ColumnType(int column) = 0;
    virtual const char* GetText(int column) = 0;
    virtual bool GetBool(int column) = 0;
    virtual int GetInt(int column) = 0;
    virtual float GetFloat(int column) = 0;
};

class IDatabaseConnection1 : public IDatabaseUnknown {
public:
    virtual IDatabaseQuery1* Query(const char* sql, int length) = 0;
};

} // namespace Database
