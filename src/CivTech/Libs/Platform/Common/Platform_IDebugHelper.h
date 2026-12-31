#pragma once

namespace Platform {
class IDebugHelper {
public:
    enum class Options : unsigned int {};

    virtual ~IDebugHelper() = default;
    virtual bool ShouldIgnoreExceptions() const = 0;
    virtual void EnableExceptionHandling() = 0;
    virtual void DisableExceptionHandling() = 0;
    virtual void SetOptions(Options) = 0;
    virtual void ClearOptions(Options) = 0;
    virtual Options GetOptions() const = 0;
    virtual bool HasOptions(Options) = 0;
    virtual void RegisterAdditionalExceptionHandler(void*) = 0;
    virtual void LoadSymbols() = 0;
    virtual void LoadSymbols(void*) = 0;
    virtual void UnloadSymbols(void*) = 0;
};

IDebugHelper* GetDebugHelper();
}
