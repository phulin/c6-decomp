#include "Engine.hpp"

#include <cstdarg>
#include <cstdio>
#include <utility>

#include "Data/TypedVariantMap.hpp"
#include "FAutoArchiveFactory.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Interfaces/IScriptSystem1.hpp"
#include "Types/guid_t.hpp"

using namespace GameCore;

FAutoArchiveFactory::~FAutoArchiveFactory() = default;

namespace {

// Only loading a saved game uses the registered types.
class ArchiveFactory final : public FAutoArchiveFactory {
    void RegisterAutoArchiveType(AutoVariableString, Create, Destroy) override {}
    void UnRegisterAutoArchiveType(AutoVariableString) override {}
};

// GameCore fills these in before it asks scripts about an event.
class NoArguments final : public Interfaces::IScriptSystemArgs1 {
    void Push(bool) override {}
    void Push(const char*, std::size_t) override {}
    void Push(int) override {}
    void Push(float) override {}
    void PushNULL() override {}
    void Push(Interfaces::IScriptSystemArg1*) override {}
    void Push(const Data::TypedVariantKeyedContainer&) override {}
    void Push(Data::TypedVariantKeyedContainer&&) override {}
};

// GameCore never gets a Lua state, so it runs no Lua. The map script and
// WorldCongress.lua have C++ versions.
class NoScripts final : public Interfaces::IScriptSystem1 {
    using IScriptSystemArgs1 = Interfaces::IScriptSystemArgs1;
    lua_State* CreateLuaThread(const char*, bool) override { return nullptr; }
    void FreeLuaThread(lua_State*) override {}
    void ExposeStateToTuner(lua_State*) override {}
    bool LoadFile(lua_State*, const wchar_t*) override { return false; }
    bool FileExists(const wchar_t*, bool) override { return false; }
    unsigned int GetGameplayScriptCount() override { return 0; }
    const wchar_t* GetGameplayScript(unsigned int) override { return nullptr; }
    IScriptSystemArgs1* CreateArgs() override { return &arguments_; }
    IScriptSystemArgs1* CreateArgs(unsigned int) override { return &arguments_; }
    void DestroyArgs(IScriptSystemArgs1*) override {}
    bool CallCFunction(lua_State*, int (*)(lua_State*), void*) override { return false; }
    bool CallFunction(lua_State*, unsigned int, unsigned int) override { return false; }
    bool CallHook(const char*, IScriptSystemArgs1*, bool&) override { return false; }
    bool CallProcessor(const char*, IScriptSystemArgs1*, Data::TypedVariantKeyedContainer&) override { return false; }
    bool CallAccumulator(const char*, IScriptSystemArgs1*, int&) override { return false; }
    bool CallAccumulator(const char*, IScriptSystemArgs1*, float&) override { return false; }
    bool CallTestAll(const char*, IScriptSystemArgs1*, bool&) override { return false; }
    bool CallTestAny(const char*, IScriptSystemArgs1*, bool&) override { return false; }
    bool SendLuaEvent(EventTarget, const char*, IScriptSystemArgs1*) override { return false; }
    void LuaStackToString(lua_State*, char*, std::size_t) override {}
    void PushDataVariantValue(lua_State*, const Data::TypedVariant&) override {}
    void PushDataVariantMap(lua_State*, const Data::TypedVariantKeyedContainer&, bool) override {}
    void PushDataVariantMapOrNil(lua_State*, const Data::TypedVariantKeyedContainer&, bool) override {}
    void ToVariantValue(lua_State*, Data::TypedVariant*, Data::TypedVariantManager*, int) override {}
    void TableToTypedVariantMap(lua_State*, int, Data::TypedVariantMap*) override {}
    void TableToTypedVariantMap(lua_State*, int, Data::TypedVariantVectorMap*) override {}
    void LockAccess() override {}
    void UnlockAccess() override {}
    void PumpGarbage(lua_State*) override {}
    void Log(const char*) override {}

    NoArguments arguments_;
};

constexpr unsigned DatabaseLog = 219963701;

// Prints one log and drops the rest.
class LogFile final : public Interfaces::ILogFile1 {
public:
    explicit LogFile(bool print) : print_(print) {}
    void* QueryInterface(Types::GUID) override { return this; }
    void Destroy() override {}
    void Message(const char* format, ...) override {
        va_list arguments;
        va_start(arguments, format);
        Print(format, arguments);
        va_end(arguments);
    }
    void MessageP(const char* text) override { Message("%s", text); }
    void MessageV(const char* format, ...) override {
        va_list arguments;
        va_start(arguments, format);
        Print(format, arguments);
        va_end(arguments);
    }
    void SetOptions(unsigned) override {}
    unsigned GetOptions() const override { return 0; }
    bool IsEnabled() const override { return print_; }
    bool SetEnabled(bool) override { return print_; }
    unsigned GetLevel() const override { return 0; }

private:
    void Print(const char* format, va_list arguments) {
        if (!print_) return;
        std::vfprintf(stderr, format, arguments);
        std::fputc('\n', stderr);
    }
    const bool print_;
};

class Logging final : public Interfaces::ILoggingManager1 {
    void* QueryInterface(Types::GUID) override { return this; }
    void Destroy() override {}
    bool IsEnabled() const override { return true; }
    void SetEnabled(bool) override {}
    bool IsEnabled(unsigned type) const override { return type == DatabaseLog; }
    void SetTypeEnabled(unsigned, bool) override {}
    void SetTypeLevel(unsigned, unsigned) override {}
    unsigned GetTypeLevel(unsigned) const override { return 0; }
    void SetLogFileName(unsigned, const wchar_t*, unsigned, const char*) override {}
    Interfaces::ILogFile1* GetLogFile(unsigned type) override { return type == DatabaseLog ? &database_ : &quiet_; }
    Interfaces::ILogFile1* GetLogFile(const wchar_t*, unsigned, const char*) override { return &quiet_; }

    LogFile database_{true}, quiet_{false};
};

class Engine final : public Interfaces::IEngineUtility1 {
public:
    Engine(std::string gameplay, std::string configuration)
        : gameplay_("file:" + std::move(gameplay)), configuration_("file:" + std::move(configuration)) {}

    void* QueryInterface(Types::GUID) override { return static_cast<IEngineUtility1*>(this); }
    void Destroy() override {}

    Interfaces::IScriptSystem1* GetScriptSystem() override { return &scripts_; }
    Interfaces::ILoggingManager1* GetLoggingManager() override { return &logging_; }
    Interfaces::IAchievements1* GetAchievements() override { return nullptr; }
    Interfaces::IHallofFame1* GetHallofFame() override { return nullptr; }

    // GameCore always has the lock.
    bool HasGameCoreLock() override { return true; }
    void ReleaseGameCoreLock() override {}
    void GetGameCoreLock() override {}
    bool TryGameCoreLock() override { return true; }
    bool IsGameCoreThread() override { return true; }
    // This asks whether another thread is in the middle of an update. The path
    // finder refuses to work for the screen then.
    bool IsGameCoreExecuting() override { return false; }
    bool IsAppThread() override { return true; }

    // Civ6 lets a turn reopen unless its timer ran out. There are no timers here.
    bool RequestTurnUnready(PlayerTypes, Events::TurnRequest::RequestSubTypes) override { return true; }

    // Nobody listens to events.
    int SendMessage(unsigned) override { return 0; }
    int SendMessage(Serialization::MemoryOStream&) override { return 0; }
    int SendMessageToLocal(unsigned) override { return 0; }
    int SendMessageToLocal(Serialization::MemoryOStream&) override { return 0; }
    void RegisterEvent(unsigned) override {}
    void RegisterEventParameter(unsigned, unsigned, unsigned) override {}
    int SendEvent(unsigned, Serialization::OStream&) override { return 0; }
    int SendEvent(unsigned, const Data::TypedVariantMap&) override { return 0; }
    int SendCacheUpdate(unsigned, unsigned, Events::CacheEventStreamID) override { return 0; }
    int SendCacheUpdate(unsigned, Events::CacheEventStreamID) override { return 0; }
    int SendStatus(unsigned, PlayerTypes, const Data::TypedVariantMap&) override { return 0; }
    int SendNotification(unsigned, PlayerTypes, const Data::TypedVariantMap&) override { return 0; }
    int SendConfigurationEvent(unsigned, const Data::TypedVariantVectorMap&, Data::TypedVariantMap*) override { return 0; }

    PlayerTypes GetNetworkLocalPlayerID() override { return PlayerTypes(0); }
    void GetPathList(const char*, Types::Vector<String::BufferIOPath<260>, Types::LinearAlloc::Default<1, 0>>&) override {}
    bool GetFolder(const char*, String::BufferIOPath<260>&) const override { return false; }
    void BeginReportingBlock(unsigned) override {}
    void EndReportingBlock(unsigned) override {}
    unsigned GetTypeHash(PlayerColorTypes) override { return 0; }
    const char* GetTypeName(PlayerColorTypes) override { return ""; }
    FGameSyncInterface* GetGameSyncManager() const override { return nullptr; }
    FAutoArchiveFactory* GetAutoArchiveFactory() const override { return &factory_; }
    void ActionProcessed(ActionTypes) const override {}
    bool IsRequestingPlayerReactivation(PlayerTypes) const override { return false; }
    void SetConfiguration(const Data::TypedVariantMap&) override {}
    const char* GetGameplayDatabaseUri() const override { return gameplay_.c_str(); }
    const char* GetConfigurationDatabaseUri() const override { return configuration_.c_str(); }
    bool IsModPath(const wchar_t*) const override { return false; }
    bool ResolveModPath(const wchar_t*, String::BufferIOPath<260>&) const override { return false; }
    const LocalOptions::MapType& GetLocalOptions() override { return options_; }
    const LocalOptions::MapType& GetLocalOptions(unsigned) override { return options_; }
    // The player owns every expansion.
    AllowanceTypes GetCapabilityAllowance(PlayerTypes, unsigned) const override { return AllowanceTypes::Full; }

private:
    const std::string gameplay_, configuration_;
    NoScripts scripts_;
    Logging logging_;
    mutable ArchiveFactory factory_;
    Data::TypedVariantMap options_;
};

} // namespace

Interfaces::IEngineUtility1* CreateEngine(std::string gameplay, std::string configuration) {
    return new Engine(std::move(gameplay), std::move(configuration));
}
