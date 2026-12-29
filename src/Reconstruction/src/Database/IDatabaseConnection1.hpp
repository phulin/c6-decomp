#pragma once

#include "Reconstruction/src/Database/IDatabaseUnknown.hpp"

#include <memory>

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
