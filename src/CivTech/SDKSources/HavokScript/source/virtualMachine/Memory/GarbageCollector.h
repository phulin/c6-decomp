#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace hks {

enum GC_Call_Type { GC_CALL_AUTOMATED = 0, GC_CALL_USER = 1, GC_CALL_EMERGENCY = 2, };

} // namespace hks

namespace hks {

struct VisitData_Header {
    hks::VisitData_Header * m_prev;
};

} // namespace hks

namespace hks { class ChunkHeader; }
namespace hks { class GenericChunkHeader; }
namespace hks { struct HashTable; }
namespace hks { struct HksClosure; }
namespace hks { class InternString; }
namespace hks { class MemoryManager; }
namespace hks { struct Method; }
namespace hks { union ResumeData_Entry; }
namespace hks { class StructInst; }
namespace hks { class StructProto; }
namespace hks { class UpValue; }
namespace hks { struct UserData; }
namespace hks { struct VisitData_CClosure; }
namespace hks { struct VisitData_Closure; }
namespace hks { struct VisitData_Header; }
namespace hks { struct VisitData_State; }
namespace hks { struct VisitData_StructInst; }
namespace hks { struct VisitData_Table; }
namespace hks { struct VisitData_Userdata; }
namespace hks { struct WeakStack_Entry; }
namespace hks { struct cclosure; }
struct lua_State;

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/vm-types.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/Memory/GarbageCollectorWeights.h"

#include "CivTech/SDKSources/HavokScript/source/Platform/hksTypes.h"

#include "Reconstruction/inc/jmp_buf.hpp"

namespace hks {

class GarbageCollector {
    struct WeakStack;
    struct ResumeStack;
    struct GreyStack;
    struct RemarkStack;
    struct WeakStack {
        hks::WeakStack_Entry * m_storage;
        hksInt32 m_numEntries;
        hksUint32 m_numAllocated;
    };
    struct ResumeStack {
        hks::ResumeData_Entry * m_storage;
        hksInt32 m_numEntries;
        hksUint32 m_numAllocated;
    };
    struct GreyStack {
        HksObject * m_storage;
        hksSize m_numEntries;
        hksSize m_numAllocated;
    };
    struct RemarkStack {
        hks::HashTable ** m_storage;
        hksSize m_numAllocated;
        hksSize m_numEntries;
    };
    hks::HksGcCost m_target;
    hks::HksGcCost m_stepsLeft;
    hks::HksGcCost m_stepLimit;
    hks::HksGcWeights m_costs;
    hks::HksGcCost m_unit;
    jmp_buf * m_jumpPoint;
    lua_State * m_mainState;
    lua_State * m_finalizerState;
    hks::MemoryManager * m_memory;
    hksInt32 m_phase;
    hks::GarbageCollector::ResumeStack m_resumeStack;
    hks::GarbageCollector::GreyStack m_greyStack;
    hks::GarbageCollector::RemarkStack m_remarkStack;
    hks::GarbageCollector::WeakStack m_weakStack;
    hksBool m_finalizing;
    HksObject m_safeTableValue;
    lua_State * m_startOfStateStackList;
    lua_State * m_endOfStateStackList;
    lua_State * m_currentState;
public:
    HksObject m_safeValue;
    void * m_compiler;
    void * m_bytecodeReader;
    void * m_bytecodeWriter;
private:
    hksInt32 m_pauseMultiplier;
    hks::HksGcCost m_stepMultiplier;
    bool m_stopped;
    lua_CFunction m_gcPolicy;
    hksSize m_pauseTriggerMemoryUsage;
    hksInt32 m_stepTriggerCountdown;
    hksUint32 m_stringTableIndex;
    hksUint32 m_stringTableSize;
    hks::UserData * m_lastBlackUD;
    hks::UserData * m_activeUD;
public:
    void clearFinalizerState();
private:
    void processAllCoroutines();
    void cleanWeakTables();
    void calculateRequiredSpace();
    void processInternList();
    hks::HksGcCost finalize(lua_State *, hks::UserData *);
    void error(lua_State *);
    static hksInt32 markMethod(hks::Method *);
    void markGreyStack(hksSize);
    static hksBool markInternString(hks::InternString *);
    void markUserdata_extend(hks::UserData *, hks::VisitData_Header *, hksSize);
    void markUserdata_resume(hks::ResumeData_Entry *, hksSize);
    void markUserdata_common(hks::UserData *, hks::VisitData_Userdata *, hksSize);
    void markState_extend(lua_State *, hks::VisitData_Header *, hksSize);
    void markState_resume(hks::ResumeData_Entry *, hksSize);
    void markState_common(lua_State *, hks::VisitData_State *, hksSize);
    void markStructProto(const hks::StructProto *);
    void markCClosure_extend(hks::cclosure *, hks::VisitData_Header *, hksSize);
    void markCClosure_resume(hks::ResumeData_Entry *, hksSize);
    void markCClosure_common(hks::cclosure *, hks::VisitData_CClosure *, hksSize);
    void markUpvalue(hks::UpValue *, hks::VisitData_Header *, hksSize);
    void markTable_extend(hks::HashTable *, hks::VisitData_Header *, hksSize);
    void markTable_resume(hks::ResumeData_Entry *, hksSize);
    void markTable_common(hks::HashTable *, hks::VisitData_Table *, hksSize);
    void markWeakTable(hks::HashTable *, hks::VisitData_Table *, hksSize);
    void markStruct_extend(hks::StructInst *, hks::VisitData_Header *, hksSize);
    void markStruct_resume(hks::ResumeData_Entry *, hksSize);
    void markStruct_common(hks::StructInst *, hks::VisitData_StructInst *, hksSize);
    void markClosure_extend(hks::HksClosure *, hks::VisitData_Header *, hksSize);
    void markClosure_resume(hks::ResumeData_Entry *, hksSize);
    void markClosure_common(hks::HksClosure *, hks::VisitData_Closure *, hksSize);
    hks::ResumeData_Entry * pushVisitStack(int);
    void decrementCounter(hks::HksGcCost);
    void checkIncrement(hks::VisitData_Header *);
    void checkLocalIncrement(const hks::HksGcCost);
    void pushGreyStack(const HksObject *);
    void pushTableRehashStack(hks::HashTable *);
    void pushWeakTable(hks::HashTable *, hksInt32);
    void markTObject(HksObject *, hks::VisitData_Header *, hksSize);
    void markTRegister(HksRegister, hks::VisitData_Header *, hksSize);
    void markStateStacks(hksSize);
    hksInt32 increment(lua_State *, hks::GC_Call_Type, hks::HksGcCost);
    void decrementCheckIncrement(hks::HksGcCost, hks::VisitData_Header *);
    hksBool decrementNeedJump(hks::HksGcCost);
    void createFinalizerState();
    void finalizeUserdata(lua_State *);
    static int luaWrapper_finalizeUserdata(lua_State *);
    void finalizeUserdataWorker(lua_State *);
    void finalizeALLUserdataWorker(lua_State *);
    void initVisitStack();
    void initWeakStack(int);
public:
    void shutdown();
    void saveTableValue(const HksObject *);
    hksSize getAllocatedSize() const;
    void profileDumpAllocations() const;
    void clearTableValue();
    void saveValue(const hks::HashTable *);
    void clearValue();
    void checkStep(lua_State *, hksSize);
    void writeBarrierNewObject(hks::UpValue *);
    void writeBarrierNewUserdata(hks::ChunkHeader *);
    void writeBarrier(const hks::GenericChunkHeader *, const HksObject *);
    void tableRehashBarrier(hks::HashTable *);
    void writeBarrierStringAccess(hks::InternString *);
    void stop();
    void restart();
    int setPause(int);
    void setGCPolicy(lua_CFunction);
    hks::HksGcCost setStepMul(hks::HksGcCost);
    int stepNonIncremental(lua_State *, hks::GC_Call_Type);
    int stepIncremental(lua_State *, hks::GC_Call_Type, hks::HksGcCost);
    void initialize(lua_State *, hksInt32, hks::HksGcCost, lua_CFunction, int);
    bool isMarking() const;
    hksBool isInGcCycle() const;
    bool isSweeping() const;
    hksBool isFinalizing() const;
    void checkDepth(hksSize, hks::VisitData_Header *);
    hksBool isInGC() const;
    void setWeights(const hks::HksGcWeights &);
    const hks::HksGcWeights & getWeights();
private:
    void yield(hks::VisitData_Header *);
};

} // namespace hks
