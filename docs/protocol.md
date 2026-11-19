# Server Monitor Protocol — v0.1

Wire format: NDJSON (Newline-Delimited JSON).
Each message is exactly one JSON object followed by `\n`.
Encoding: UTF-8. No length prefix in v0.1.

## Versioning
Every message MUST carry `"v": 1`. Collector MUST reject messages
with unsupported `v` (close connection, log reason).

## Message types

### metrics (Agent -> Collector, port 9000)

```json
{"type":"metrics","v":1,"host_id":"abc123","hostname":"devbox",
 "ts_ms":1710000000000,"seq":42,"cpu_pct":12.5,
 "mem_total":16000000000,"mem_used":6000000000,"load1":0.7}
