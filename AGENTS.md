# Tool usage

Set every poll and wait timeout to at least five minutes (300 seconds). Let the call return early when the operation completes or a relevant update arrives.

Set `max_output_tokens` or `max_tokens`, whichever the tool supports for limiting returned output, to 10,000.

Batch independent file reads and searches into a single tool call when practical.
