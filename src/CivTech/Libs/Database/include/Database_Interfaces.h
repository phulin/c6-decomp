#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Database/include/Database_Prototypes.h"

namespace Database {

class IDatabaseLogger {
public:
    // XP2 declaration 0x2d32a40
    // XP2 declaration 0x2d32a50
    virtual ~IDatabaseLogger() = default;
    virtual void Log(const char *, ::Database::LogTypes) = 0;
    IDatabaseLogger() = default;
};

} // namespace Database

namespace Database { class IDatabaseFunctionContext1; }

namespace Database {

class IDatabaseScalerFunction {
public:
    // XP2 declaration 0x2d322c0
    // XP2 declaration 0x2d322f0
    virtual ~IDatabaseScalerFunction();
    virtual void Execute(::Database::IDatabaseFunctionContext1 *) = 0;
};

// Linux XP2 RVA 0x2d322c0
// Linux XP2 RVA 0x2d322f0
inline IDatabaseScalerFunction::~IDatabaseScalerFunction() = default;

struct GUID;

// XP2 has only an incomplete DIE. Both host vtables start with these slots.
class IDatabaseUnknown {
public:
    virtual void* QueryInterface(GUID id) = 0;
    virtual void Destroy() = 0;

    static void operator delete(void* p) noexcept {
        if (p) static_cast<IDatabaseUnknown*>(p)->Destroy();
    }
};

// Linux Civ6 FunctionContext vtable at 0x53b32c0.
class IDatabaseFunctionContext1 : public IDatabaseUnknown {
public:
    virtual unsigned int GetArgumentCount() const = 0;
    virtual ColumnTypes GetArgumentType(unsigned int) const = 0;
    virtual const char* GetText(unsigned int) = 0;
    virtual bool GetBool(unsigned int) = 0;
    virtual int GetInt(unsigned int) = 0;
    virtual std::int64_t GetInt64(unsigned int) = 0;
    virtual double GetReal(unsigned int) = 0;
    virtual void SetErrorResult(const char*) = 0;
    virtual void SetNULLResult() = 0;
    virtual void SetResult(int) = 0;
    virtual void SetResult(std::int64_t) = 0;
    virtual void SetResult(double) = 0;
    virtual void SetResult(const char*) = 0;
    virtual void SetResult(const char*, int) = 0;
    virtual void SetResultLiteral(const char*) = 0;
};

} // namespace Database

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

namespace Database {

class IDatabaseLogger;
class IDatabaseQuery1;
class IDatabaseScalerFunction;

// Linux Civ6 Connection vtable at 0x53b30a0, through RegisterFunction (+0xe8).
class IDatabaseConnection1 : public IDatabaseUnknown {
public:
    virtual void Close() = 0;
    virtual IDatabaseQuery1* Query(const char* sql, int length) = 0;
    virtual bool Execute(const char*, int) const = 0;
    virtual bool ExecuteMultiple(const char*, int) const = 0;
    virtual int TotalChanges() const = 0;
    virtual std::int64_t LastInsertRowId() const = 0;
    virtual void Analyze() const = 0;
    virtual void Vacuum() const = 0;
    virtual int QueryCount() const = 0;
    virtual const char* QuerySQL(int) const = 0;
    virtual bool SetBusyTimeout(int) = 0;
    virtual bool BeginTransaction() = 0;
    virtual bool BeginImmediateTransaction() = 0;
    virtual bool BeginExclusiveTransaction() = 0;
    virtual bool Commit() = 0;
    virtual bool Rollback() = 0;
    virtual bool SavePoint(const char*) = 0;
    virtual bool ReleaseSavePoint(const char*) = 0;
    virtual bool RollbackTo(const char*) = 0;
    virtual bool BackupTo(IDatabaseConnection1*) const = 0;
    virtual bool BackupTo(IDatabaseConnection1*, const char*, const char*) const = 0;
    virtual bool RestoreFrom(IDatabaseConnection1*) = 0;
    virtual bool RestoreFrom(IDatabaseConnection1*, const char*, const char*) = 0;
    virtual void SetLogger(IDatabaseLogger*) = 0;
    virtual void LogMessage(const char*) const = 0;
    virtual void LogWarning(const char*) const = 0;
    virtual void LogError(const char*) const = 0;
    virtual void RegisterFunction(const char*, int, bool, IDatabaseScalerFunction*) = 0;
};

} // namespace Database

// XP2 0x290c3b1 releases the live connection through the host deallocator.
// Like IDatabaseQuery1, this interface has Destroy but no virtual destructor.
template<>
inline void std::default_delete<Database::IDatabaseConnection1>::operator()(
    Database::IDatabaseConnection1* connection) const noexcept {
    Database::IDatabaseUnknown::operator delete(connection);
}
