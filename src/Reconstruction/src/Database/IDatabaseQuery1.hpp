#pragma once

#include "CivTech/Libs/Database/include/Database_Prototypes.h"
#include "Reconstruction/src/Database/IDatabaseUnknown.hpp"

#include <memory>

namespace Database {

// Linux Civ6 Query vtable at 0x53b3440, indexed getters at +0xe8, named getters at +0x120.
class IDatabaseQuery1 : public IDatabaseUnknown {
public:
    virtual bool Execute() = 0;
    virtual bool TryExecute() = 0;
    virtual bool Step() = 0;
    virtual bool IsBusy() const = 0;
    virtual bool IsReadOnly() const = 0;
    virtual bool Reset() = 0;
    virtual bool TryReset() = 0;
    virtual void Release() = 0;
    virtual bool Bind(int parameter, const char* text, int length, bool copy) = 0;
    virtual bool Bind(int parameter, const char* text, bool copy) = 0;
    virtual bool Bind(int parameter, double value) = 0;
    virtual bool Bind(int parameter, int value) = 0;
    virtual bool Bind(int parameter, std::int64_t value) = 0;
    virtual bool BindNULL(int parameter) = 0;
    virtual bool BindBlob(int parameter, void* data, int length) = 0;
    virtual bool BindBlobCopy(int parameter, void* data, int length) = 0;
    virtual bool BindText(int parameter, const char* text, int length) = 0;
    virtual bool BindTextCopy(int parameter, const char* text, int length) = 0;
    virtual int ParameterCount() const = 0;
    virtual int ParameterIndex(const char* name) const = 0;
    virtual const char* ParameterName(int parameter) const = 0;
    virtual int ColumnCount() const = 0;
    virtual const char* ColumnName(int column) = 0;
    virtual const char* ColumnTypeName(int column) = 0;
    virtual ColumnTypes ColumnType(int column) = 0;
    virtual bool HasColumn(const char* name) = 0;
    virtual int ColumnPosition(const char* name) = 0;
    virtual const char* GetText(int column) = 0;
    virtual bool GetBool(int column) = 0;
    virtual int GetInt(int column) = 0;
    virtual std::int64_t GetInt64(int column) = 0;
    virtual double GetReal(int column) = 0;
    virtual double GetDouble(int column) = 0;
    virtual float GetFloat(int column) = 0;

    // Clang keeps declaration order. MSVC groups overloads by name
    // and puts the named-column overload before its indexed counterpart.
    virtual const char* GetText(const char* column) = 0;
    virtual bool GetBool(const char* column) = 0;
    virtual int GetInt(const char* column) = 0;
    virtual std::int64_t GetInt64(const char* column) = 0;
    virtual double GetReal(const char* column) = 0;
    virtual double GetDouble(const char* column) = 0;
    virtual float GetFloat(const char* column) = 0;
};

using QueryPtr = std::unique_ptr<IDatabaseQuery1>;

} // namespace Database

// XP2 0x2d5cbc0 releases a live interface through the class deallocator.
// The host's interface has no virtual destructor. An ordinary C++17
// delete expression would end its lifetime before the Destroy dispatch.
template<>
inline void std::default_delete<Database::IDatabaseQuery1>::operator()(
    Database::IDatabaseQuery1* query) const noexcept {
    Database::IDatabaseUnknown::operator delete(query);
}
