#pragma once

#include "CivTech/Libs/Database/include/Database_Prototypes.h"
#include "Reconstruction/src/Database/IDatabaseUnknown.hpp"

namespace Database {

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
