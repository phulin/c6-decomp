#pragma once

#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

#include <cstdlib>

// The host compares all 16 bytes at 0x395dcd4. These doubles never inspect IDs.
struct Database::GUID { unsigned char bytes[16]; };

namespace Test {

struct ConnectionBase : Database::IDatabaseConnection1 {
    Database::IDatabaseQuery1* Query(const char*, int) override { std::abort(); }
    void* QueryInterface(Database::GUID) override { std::abort(); }
    void Destroy() override { std::abort(); }
    void Close() override { std::abort(); }
    bool Execute(const char*, int) const override { std::abort(); }
    bool ExecuteMultiple(const char*, int) const override { std::abort(); }
    int TotalChanges() const override { std::abort(); }
    long LastInsertRowId() const override { std::abort(); }
    void Analyze() const override { std::abort(); }
    void Vacuum() const override { std::abort(); }
    int QueryCount() const override { std::abort(); }
    const char* QuerySQL(int) const override { std::abort(); }
    bool SetBusyTimeout(int) override { std::abort(); }
    bool BeginTransaction() override { std::abort(); }
    bool BeginImmediateTransaction() override { std::abort(); }
    bool BeginExclusiveTransaction() override { std::abort(); }
    bool Commit() override { std::abort(); }
    bool Rollback() override { std::abort(); }
    bool SavePoint(const char*) override { std::abort(); }
    bool ReleaseSavePoint(const char*) override { std::abort(); }
    bool RollbackTo(const char*) override { std::abort(); }
    bool BackupTo(IDatabaseConnection1*) const override { std::abort(); }
    bool BackupTo(IDatabaseConnection1*, const char*, const char*) const override { std::abort(); }
    bool RestoreFrom(IDatabaseConnection1*) override { std::abort(); }
    bool RestoreFrom(IDatabaseConnection1*, const char*, const char*) override { std::abort(); }
    void SetLogger(Database::IDatabaseLogger*) override { std::abort(); }
    void LogMessage(const char*) const override { std::abort(); }
    void LogWarning(const char*) const override { std::abort(); }
    void LogError(const char*) const override { std::abort(); }
    void RegisterFunction(const char*, int, bool, Database::IDatabaseScalerFunction*) override { std::abort(); }
};

} // namespace Test
