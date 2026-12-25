#include "FAutoArchive.hpp"
#include "AutoArchive/String.inl"
#include "FAutoVariableBase.hpp"
#include "FGameSyncInterface.hpp"
#include "Platform/Logging.hpp"
#include "Platform/Memory.hpp"
#include "Platform/String.hpp"
#include "AutoVariableNameMap.hpp"
#include <algorithm>
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "fastdelegate/FastDelegate1.inl"
#include <sstream>

namespace fastdelegate {
inline DelegateMemento::DelegateMemento() : m_pthis(nullptr), m_pFunction(nullptr) {}
inline void DelegateMemento::clear() {
    m_pthis = nullptr;
    m_pFunction = nullptr;
}
inline void DelegateMemento::SetMementoFrom(const DelegateMemento& right) {
    m_pFunction = right.m_pFunction;
    m_pthis = right.m_pthis;
}
}

constexpr uint64 INVALID_ARCHIVE_ID = 0xffffffff;

inline uint64 FAutoArchiveHeader::GetID() const { return m_id; }
inline void FAutoArchiveHeader::SetID(uint64 id) { m_id = id; }
inline const AutoVariableString FAutoArchiveHeader::GetTypeName() const { return m_typeName; }

namespace {
template<class T>
void Read(Serialization::IStream& stream, T& value) {
    Serialization::IStream::ReadRequest request(sizeof(value), 16);
    stream.Read(request, &value, sizeof(value));
    stream.Block();
}

template<class T>
void Write(Serialization::OStream& stream, const T& value) { stream.Write(&value, sizeof(value)); }
}

inline Serialization::IStream::ReadRequest::ReadRequest(size_t size, size_t alignment)
    : m_uiStart(UINT32_MAX), m_uiSize(size), m_uiAlignment(alignment) {}

// Linux Civ6 VA 0x3c45114
Serialization::OStream& operator<<(Serialization::OStream& stream, const FAutoArchiveHeader& header) {
    header.save(stream);
    return stream;
}

// Linux Civ6 VA 0x3c45128
void FAutoArchiveHeader::save(Serialization::OStream& stream) const {
    Write(stream, m_id);
    Write(stream, m_priority);
    const int size = m_typeName.size();
    Write(stream, size);
    stream.Write(m_typeName.c_str(), size);
}

// Linux Civ6 VA 0x3c45195
Serialization::IStream& operator>>(Serialization::IStream& stream, FAutoArchiveHeader& header) {
    header.load(stream);
    return stream;
}

// Linux Civ6 VA 0x3c451aa
void FAutoArchiveHeader::load(Serialization::IStream& stream) {
    Read(stream, m_id);
    Read(stream, m_priority);
    int size;
    Read(stream, size);
    eastl::vector<char> name(size);
    stream.Read(Serialization::IStream::ReadRequest(size, 16), name.data(), size);
    m_typeName.assign(name.data(), size);
}

// Linux Civ6 VA 0x3c4535e
FAutoArchiveHeader::FAutoArchiveHeader() : m_id(INVALID_ARCHIVE_ID) {}

// Linux Civ6 VA 0x3c45384
FAutoArchiveHeader::FAutoArchiveHeader(AutoVariableString typeName)
    : m_id(INVALID_ARCHIVE_ID), m_typeName(typeName), m_priority(0) {}

// Linux Civ6 VA 0x3c453b8
const AutoVariableString FAutoArchiveHeader::GetDebugName() const {
    std::ostringstream stream;
    stream << GetTypeName().c_str() << " " << GetDebugID().c_str();
    return AutoVariableString(stream.str().c_str());
}

// Linux Civ6 VA 0x3c456ec
const AutoVariableString FAutoArchiveHeader::GetDebugID() const {
    const short* const parts = reinterpret_cast<const short*>(&m_id);
    AutoVariableString text;
    text.reserve(64);
    text.sprintf("%i-%i-%i", parts[0], parts[1], reinterpret_cast<const int*>(&m_id)[1]);
    return text;
}

#define LOG_ERROR(...) \
    do { \
        unsigned long enabled = 1; \
        unsigned long displayAssert = 1; \
        Platform::GetLoggingOptions(enabled, displayAssert); \
        char text[0x118]; \
        const unsigned int length = Platform::snprintf(text, 0x117, __VA_ARGS__); \
        Platform::LogEvent(L"AutoArchive.csv", text, length); \
    } while (false)

// Linux Civ6 VA 0x3c45760
FAutoArchive::FAutoArchive(const AutoVariableString& typeName, FGameSyncInterface* syncManager)
    : registered(false), gameSyncManager(syncManager), header(typeName) {}

// Linux Civ6 VA 0x3c458bc
FAutoArchive::FAutoArchive() : registered(false), gameSyncManager(nullptr) {}

// Linux Civ6 VA 0x3c45918
FAutoArchive::~FAutoArchive() { UnregisterAutoArchiveInstance(); }

// Linux Civ6 VA 0x3c459c8
void FAutoArchive::UnregisterAutoArchiveInstance() {
    if (registered) {
        gameSyncManager->UnregisterAutoArchiveInstance(this);
        registered = false;
    }
}

// Linux Civ6 VA 0x3c459e8
void FAutoArchive::add(FAutoVariableBase& variable) { variables.push_back(&variable); }

// Linux Civ6 VA 0x3c45a10
void FAutoArchive::remove(FAutoVariableBase& variable) {
    const auto it = std::find(variables.begin(), variables.end(), &variable);
    if (it != variables.end()) variables.erase(it);
}

// Linux Civ6 VA 0x3c45a64
void FAutoArchive::save(Serialization::OStream& stream) const {
    header.save(stream);
    for (auto it = variables.begin(); it != variables.end(); ++it) (*it)->save(stream);
}

// Linux Civ6 VA 0x3c45a9a
void FAutoArchive::load(Serialization::IStream& stream) {
    UnregisterAutoArchiveInstance();
    header.load(stream);
    for (auto it = variables.begin(); it != variables.end(); ++it) (*it)->load(stream);
    RegisterAutoArchiveInstance();
}

// Linux Civ6 VA 0x3c45b12
void FAutoArchive::RegisterAutoArchiveInstance() {
    if (gameSyncManager && header.GetID() != INVALID_ARCHIVE_ID && gameSyncManager->RegisterAutoArchiveInstance(this)) {
        registered = true;
    }
}

// Linux Civ6 VA 0x3c46cd4
unsigned int FAutoArchive::getAutoVariableId(FAutoVariableBase* variable) const {
    unsigned int id = -1;
    if (variable) {
        const auto it = std::find(variables.begin(), variables.end(), variable);
        if (it != variables.end()) {
            id = it - variables.begin();
        } else {
        LOG_ERROR("getAutoVariableId error: Unable to find AutoVariable=%s in AutoArchive=%s @summary getAutoVariableId error: Unable to find autoVariable=%s in AutoArchiveType=%s @assign bolson\r\n",
                  variable->name().c_str(), header.GetDebugName().c_str(), variable->name().c_str(), header.GetTypeName().c_str());
        }
    } else {
        LOG_ERROR("getAutoVariableId error: null AutoVariable, AutoArchive=%s @summary getAutoVariableId error: null AutoVariable, AutoArchiveType=%s @assign bolson\r\n",
                  header.GetDebugName().c_str(), header.GetTypeName().c_str());
    }
    return id;
}

// Linux Civ6 VA 0x3c46ff6
void FAutoArchive::SetDebugFullPayloadDeltaUnion(bool) {}

// Linux Civ6 VA 0x3c470a6
void FAutoArchive::SetID(std::uint64_t id) {
    if (header.GetID() != id) {
        UnregisterAutoArchiveInstance();
        header.SetID(id);
        RegisterAutoArchiveInstance();
    }
}

// Linux Civ6 VA 0x3c47148
void FAutoArchive::SetDeltaDesyncCallback(FAutoVariableBase* variable, desyncCallbackFunction callback) {
    if (!variable) {
        LOG_ERROR("SetDeltaDesyncCallback error, called with null autoVariable, AutoArchive: %s @assign bolson @summary SetDeltaDesyncCallback error, called with null autoVariable, AutoArchiveType: %s\r\n",
                  header.GetDebugName().c_str(), header.GetTypeName().c_str());
        return;
    }
    const unsigned int id = getAutoVariableId(variable);
    if (id == static_cast<unsigned int>(-1)) {
        LOG_ERROR("SetDeltaDesyncCallback error, unable to find AutoVariableId for AutoVariable: %s, AutoArchive: %s @assign bolson @summary SetDeltaDesyncCallback error, unable to find AutoVariableId for AutoVariable: %s, AutoArchiveType: %s\r\n",
                  variable->name().c_str(), header.GetDebugName().c_str(), variable->name().c_str(), header.GetTypeName().c_str());
        return;
    }
    for (auto it = callbacks.begin(); it != callbacks.end(); ++it) {
        if (it->first == id) {
            LOG_ERROR("SetDeltaDesyncCallback error, callback already exists! AutoArchive: %s, AutoVariable: %s @assign bolson @summary SetDeltaDesyncCallback error, callback already exists! AutoArchiveType: %s, AutoVariable: %s\r\n",
                      header.GetDebugName().c_str(), variable->name().c_str(), header.GetTypeName().c_str(), variable->name().c_str());
            it->second = callback;
            return;
        }
    }
    callbacks.push_back(std::make_pair(id, callback));
}

using ClassNameMaps = eastl::hash_map<unsigned int, AutoVariableNameMap>;
static unsigned int s_nextMapID;
static ClassNameMaps* s_classNameMaps;

// Linux Civ6 VA 0x3c47676
unsigned int FAutoArchive_CreateClassNameMap() { return ++s_nextMapID; }

// Linux Civ6 VA 0x3c47685
AutoVariableNameMap* FAutoArchive_GetClassNameMap(unsigned int mapID) {
    if (!s_classNameMaps) {
        s_classNameMaps = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../CivTech/Libs/AutoVariable/../../../CivTech/Libs/AutoVariable/FAutoArchive.cpp", 0x2c5, 0x24, 0) ClassNameMaps;
    }
    ClassNameMaps::iterator it = s_classNameMaps->find(mapID);
    if (it != s_classNameMaps->end()) return &it->second;
    return &s_classNameMaps->insert(mapID).first->second;
}

// Linux Civ6 VA 0x3c4773b
void FAutoArchive_ShutdownClassNameMap() {
    delete s_classNameMaps;
    s_classNameMaps = nullptr;
}
