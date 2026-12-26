#pragma once
// Civ6's thin layer over SQLite.
#include <memory>
#include <vector>

#include "Database/IDatabaseConnection1.hpp"
#include "Database/IDatabaseFunctionContext1.hpp"
#include "Database/IDatabaseLogger.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "Database/IDatabaseScalerFunction.hpp"

struct sqlite3;
struct sqlite3_context;
struct Mem;
typedef struct Mem sqlite3_value;
struct sqlite3_stmt;

namespace Database {

struct GUID {
    unsigned int data1;
    unsigned short data2;
    unsigned short data3;
    unsigned char data4[8];
};
bool operator==(const GUID& left, const GUID& right);

class IDatabaseAggregateFunction {
public:
    virtual ~IDatabaseAggregateFunction() {}
    virtual void Step(IDatabaseFunctionContext1* context) = 0;
    virtual void Finalize(IDatabaseFunctionContext1* context) = 0;
};

class IDatabaseMemoryAllocator {
public:
    virtual ~IDatabaseMemoryAllocator() {}
    virtual void* Allocate(int bytes) = 0;
    virtual void* Reallocate(void* data, int bytes) = 0;
    virtual void Free(void* data) = 0;
    virtual int GetSize(void* data) = 0;
    virtual int RoundUp(int bytes) = 0;
};

bool Initialize();
bool Initialize(IDatabaseMemoryAllocator* allocator, void (*release)(void*));
bool Shutdown();
IDatabaseConnection1* CreateConnection(const char* path, int flags, IDatabaseLogger* logger);
void SetDefaultLogger(IDatabaseLogger* logger);
unsigned int Hash(const char* text);

namespace MemoryManagement {
int DummyInitialize(void*);
void DummyShutdown(void*);
void Initialize(IDatabaseMemoryAllocator* allocator, void (*release)(void*));
void* Allocate(int bytes);
void Free(void* data);
void* Reallocate(void* data, int bytes);
int Size(void* data);
int Roundup(int bytes);
void Shutdown();

class DefaultAllocator : public IDatabaseMemoryAllocator {
public:
    void* Allocate(int bytes) override;
    void* Reallocate(void* data, int bytes) override;
    void Free(void* data) override;
    int GetSize(void* data) override;
    int RoundUp(int bytes) override;
};
} // namespace MemoryManagement

// Passes messages on to the process-wide logger, if there is one.
class DefaultLogger : public IDatabaseLogger {
public:
    void Log(const char* message, LogTypes type) override;
    static void* operator new(std::size_t bytes);
    static void operator delete(void* data);
};

class Connection : public IDatabaseConnection1 {
public:
    Connection(sqlite3* database, IDatabaseLogger* logger);
    ~Connection();
    static void* operator new(std::size_t bytes);
    static void operator delete(void* data);

    void* QueryInterface(GUID id) override;
    void Destroy() override;
    void Close() override;
    IDatabaseQuery1* Query(const char* sql, int length) override;
    bool Execute(const char* sql, int length) const override;
    bool ExecuteMultiple(const char* sql, int length) const override;
    int TotalChanges() const override;
    long LastInsertRowId() const override;
    void Analyze() const override;
    void Vacuum() const override;
    int QueryCount() const override;
    const char* QuerySQL(int query) const override;
    bool SetBusyTimeout(int milliseconds) override;
    bool BeginTransaction() override;
    bool BeginImmediateTransaction() override;
    bool BeginExclusiveTransaction() override;
    bool Commit() override;
    bool Rollback() override;
    bool SavePoint(const char* name) override;
    bool ReleaseSavePoint(const char* name) override;
    bool RollbackTo(const char* name) override;
    bool BackupTo(IDatabaseConnection1* target) const override;
    bool BackupTo(IDatabaseConnection1* target, const char* targetName, const char* sourceName) const override;
    bool RestoreFrom(IDatabaseConnection1* source) override;
    bool RestoreFrom(IDatabaseConnection1* source, const char* sourceName, const char* targetName) override;
    void SetLogger(IDatabaseLogger* logger) override;
    void LogMessage(const char* message) const override;
    void LogWarning(const char* message) const override;
    void LogError(const char* message) const override;
    void RegisterFunction(const char* name, int arguments, bool deterministic, IDatabaseScalerFunction* function) override;
    virtual void RegisterFunction(const char* name, int arguments, bool deterministic, IDatabaseAggregateFunction* function);
    virtual int UnRegisterFunction(const char* name);
    virtual void LogMemoryStats();
    virtual bool ValidateFKConstraints() const;
    virtual int ErrorCode() const;
    virtual const char* ErrorMessage() const;
    virtual int SqliteVersionCode() const;
    virtual const char* SqliteVersionString() const;
    virtual sqlite3* Sqlite3();

    int IncrementReference();
    int DecrementReference();
    int GetReferenceCount();
    sqlite3* GetSQLite();
    bool Report(int result) const;
    sqlite3_stmt* AcquireStatement(const char* sql, int length) const;
    void ReleaseStatement(sqlite3_stmt* statement) const;

private:
    int m_iReferences;
    sqlite3* m_pDatabase;
    std::unique_ptr<IDatabaseLogger> m_pLogger;
};

class Query : public IDatabaseQuery1 {
public:
    Query(Connection& connection, sqlite3_stmt* statement);
    static void* operator new(std::size_t bytes);
    static void operator delete(void* data);

    void* QueryInterface(GUID id) override;
    void Destroy() override;
    bool Execute() override;
    bool TryExecute() override;
    bool Step() override;
    bool IsBusy() const override;
    bool IsReadOnly() const override;
    bool Reset() override;
    bool TryReset() override;
    void Release() override;
    bool Bind(int parameter, const char* text, int length, bool copy) override;
    bool Bind(int parameter, const char* text, bool copy) override;
    bool Bind(int parameter, double value) override;
    bool Bind(int parameter, int value) override;
    bool Bind(int parameter, long value) override;
    bool BindNULL(int parameter) override;
    bool BindBlob(int parameter, void* data, int length) override;
    bool BindBlobCopy(int parameter, void* data, int length) override;
    bool BindText(int parameter, const char* text, int length) override;
    bool BindTextCopy(int parameter, const char* text, int length) override;
    int ParameterCount() const override;
    int ParameterIndex(const char* name) const override;
    const char* ParameterName(int parameter) const override;
    int ColumnCount() const override;
    const char* ColumnName(int column) override;
    const char* ColumnTypeName(int column) override;
    ColumnTypes ColumnType(int column) override;
    bool HasColumn(const char* name) override;
    int ColumnPosition(const char* name) override;
    const char* GetText(int column) override;
    bool GetBool(int column) override;
    int GetInt(int column) override;
    long GetInt64(int column) override;
    double GetReal(int column) override;
    double GetDouble(int column) override;
    float GetFloat(int column) override;
    virtual const char* GetText(const char* column);
    virtual bool GetBool(const char* column);
    virtual int GetInt(const char* column);
    virtual long GetInt64(const char* column);
    virtual double GetReal(const char* column);
    virtual double GetDouble(const char* column);
    virtual float GetFloat(const char* column);
    virtual sqlite3_stmt* Sqlite3Stmt();
    virtual ~Query();

    int IncrementReference();
    int DecrementReference();
    int GetReferenceCount();

private:
    void HashColumnPositions();

    int m_iReferences;
    Connection* m_pConnection;
    sqlite3_stmt* m_pStatement;
    std::vector<unsigned int> m_ColumnHashes;
};

class FunctionContext : public IDatabaseFunctionContext1 {
public:
    FunctionContext(sqlite3_context* context, unsigned int arguments, sqlite3_value** values);
    static void* operator new(std::size_t bytes);
    static void operator delete(void* data);

    void* QueryInterface(GUID id) override;
    void Destroy() override;
    unsigned int GetArgumentCount() const override;
    ColumnTypes GetArgumentType(unsigned int argument) const override;
    const char* GetText(unsigned int argument) override;
    bool GetBool(unsigned int argument) override;
    int GetInt(unsigned int argument) override;
    long GetInt64(unsigned int argument) override;
    double GetReal(unsigned int argument) override;
    void SetErrorResult(const char* message) override;
    void SetNULLResult() override;
    void SetResult(int value) override;
    void SetResult(long value) override;
    void SetResult(double value) override;
    void SetResult(const char* text) override;
    void SetResult(const char* text, int length) override;
    void SetResultLiteral(const char* text) override;
    virtual ~FunctionContext();

    int IncrementReference();
    int DecrementReference();
    int GetReferenceCount();
    sqlite3_context* Sqlite3Context();
    sqlite3_value** Sqlite3Values();

private:
    int m_iReferences;
    sqlite3_context* m_pContext;
    unsigned int m_uiArguments;
    sqlite3_value** m_pValues;
};

} // namespace Database
