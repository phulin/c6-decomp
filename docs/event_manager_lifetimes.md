# Event stream manager construction

XP2 DWARF marks the default constructors of IComponentManager and its
44 derived managers as artificial. Each object occupies a single pointer.
The [constructor records](functions/event_manager_lifetimes.tsv) point to
the classes whose implicit constructors install the corresponding vtables.
No manager owns additional state. The base lists GetLogFile before
LogStatus to match their native slots at offsets 8 and 16.

Run `python3 tools/event_manager_lifetimes.py` with Clang 18 and the local
XP2 class and graph caches. It checks the allocation, construction and
registration sequence in each derived Initialize caller. The native
allocation goes directly to default construction. With inlining disabled,
Clang emits the same constructor call for placement default construction.
Placement value initialization also clears the pointer word before the call.
The check verifies both forms separately and compares each emitted C2 body
byte for byte with XP2 after resolving the base call and vtable relocation.

A focused executable constructs every type using the production classes
and checks the unadjusted base pointer, dynamic type and all five virtual
targets against the XP2 slot index. GetStatus is checked by declaring
class and method name because EntryStatusList still stands in for the
native EASTL list. The test inspects the methods without invoking them.
Event delivery, registration behavior and the virtual bodies remain pending.
