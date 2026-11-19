# Server Monitor — Architecture

## Context (v0.1)

```mermaid
graph LR
  A["Agent<br/>C++ / Linux"] -- "NDJSON / TCP :9000" --> C["Collector<br/>C++"]
  C -- "SQLite INSERT" --> DB[("samples.db")]
  Q["Dashboard<br/>Qt"] -- "NDJSON / TCP :9001 query" --> C
  C -- "NDJSON response" --> Q
