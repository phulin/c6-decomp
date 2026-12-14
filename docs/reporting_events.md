# XP2 reporting events

[Function records](functions/reporting_events.tsv) cover the 32 Send overloads, event
parameters, context checks, cache dispatch and value lifetime. The source of
the signatures is XP2 DWARF (Reporting_Event.h, Reporting_Value.h and the
cache dispatcher and event data classes) and the GNU symbol table. This is
a source reconstruction with the simulator's typed variant storage.

## Dispatch

A scan of the pinned GNU instruction listings from 0x2d49430 through
0x2d4b1bf checked the enable and suspension gates, failure value, immediate
parameter hashes in order, cache call and engine slot for every direct
sender. The fixed-point overload instead tail-calls the float overload.
The map-reference entry borrows its map. Each of the remaining 30 direct
senders constructs a map and releases it on normal return and unwinding.
The seven Value overloads have one GetKey, GetValue and SetVariant sequence
for each argument. All 18 two-Value call sites have two destructor calls
immediately following the send. The six array constructors match the Civ6
TypedVariantManager entries at 0x395e4d0 and 0x395e590 through 0x395e650
for type, width, count and the 0x01000000 ownership flag. The char16
constructor tests the pointer for null and calls Set(bool).

The static enable bytes at 0x3c00649 and 0x3bffce8 both start at one.
Cache dispatch walks the registered vector in insertion order. The
GetEventData switch separates float and integer slots one and two. XP2
stores the third parameter only in the map. For the location hash, plain
Send uses type 0 with an eight-byte payload. The Value constructor uses
type 13. The engine utility vtable in Civ6 starts at 0x53a6c80. The
entry at 0x53a6c90 + 0xa8 resolves to SendEvent at 0x32b4260.

## Limits

The simulator tolerates a missing WorldBuilder instance and returns -1
after cache dispatch if no engine is bound. The engine's own subscribers,
cache initialization and teardown, host string composition and the
nested WorldBuilder managers remain outside this path. Use registration
before sending and keep captured listeners alive for the dispatcher
lifetime. The focused checks use synthetic events and a test engine.
No original process was invoked.
