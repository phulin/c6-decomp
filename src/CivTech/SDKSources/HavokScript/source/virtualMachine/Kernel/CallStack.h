#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct HksObject;
namespace hks { struct HksClosure; }
struct hksInstruction;
struct lua_State;

#include "CivTech/SDKSources/HavokScript/source/Platform/hksTypes.h"
#include "CivTech/SDKSources/HavokScript/source/Platform/hksTypes.h"
#include "CivTech/SDKSources/HavokScript/source/Platform/hksTypes.h"

namespace hks {

class CallStack {
    struct ActivationRecord;
    struct ActivationRecord {
        HksObject * m_base;
        const hksInstruction * m_returnAddress;
        hksShort16 m_tailCallDepth;
        hksShort16 m_numVarargs;
        hksInt32 m_numExpectedReturns;
    };
    hks::CallStack::ActivationRecord * m_records;
    hks::CallStack::ActivationRecord * m_lastrecord;
    hks::CallStack::ActivationRecord * m_current;
    const hksInstruction * m_current_lua_pc;
    const hksInstruction * m_hook_return_addr;
    hksInt32 m_hook_level;
    void scrubRecord(hks::CallStack::ActivationRecord &);
    hks::CallStack::ActivationRecord & pushRecord(lua_State *);
    void popRecord(hks::CallStack::ActivationRecord *);
    HksObject * adjustLuaParams(lua_State *, hks::HksClosure *, HksObject *, HksObject *);
    void grow(lua_State *);
    void createArgTable(lua_State *, hks::HksClosure *, HksObject *, HksObject *);
public:
    void checkInvariants(lua_State *) const;
    void init(lua_State *, lua_State *);
    void initApiStack(lua_State *, lua_State *);
    void growApiStack(lua_State *, hksInt32);
    void recoverFromError(lua_State *, const hksInt32, HksObject *);
    HksObject * functionReturn(lua_State *, hksInt32, HksObject *, bool);
    HksObject * functionReturn(lua_State *, hksInt32, HksObject *, bool, hks::HksClosure *&, const hksInstruction *&);
    void functionTailCall(lua_State *, HksObject *, HksObject *);
    void saveCurrentPC(const hksInstruction *);
    hksInt32 getLevel() const;
    hks::CallStack::ActivationRecord * getFirstRecord() const;
    hksSize getAllocatedSize() const;
    HksObject * getBase(lua_State *, int) const;
    HksObject * getTop(lua_State *, int) const;
    HksObject * getFunction(lua_State *, int) const;
    bool isLua(lua_State *, int) const;
    hks::HksClosure * getLuaFunction(lua_State *, int) const;
    hksInt32 getTailCallDepth(int) const;
    const hksInstruction * getPC(lua_State *, int) const;
    bool containsAnyLua(lua_State *) const;
    HksObject * getCurrentFunction(lua_State *) const;
    bool isCurrentLua(lua_State *) const;
    hks::HksClosure * getCurrentLuaFunction(lua_State *) const;
    hksInt32 getCurrentTailCallDepth() const;
    hksInt32 getCurrentNumVarArgs() const;
    void beginCHook(const hksInstruction *);
    void endCHook();
};

} // namespace hks
