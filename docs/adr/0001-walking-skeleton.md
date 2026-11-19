# ADR-0001: Walking Skeleton First

## Status
Accepted — 2026-11-19

## Context
Before any vertical feature, we need at least one byte of real data to
travel the whole path: Agent -> Collector -> SQLite -> Dashboard. Prior
attempts stalled in "design-only" phase.

## Decision
Build a walking skeleton first:
- Agent sends CPU/RAM/Load as NDJSON over TCP.
- Collector stores raw samples in SQLite.
- Dashboard queries last N samples and shows them.

No auth, no TLS, no disk metrics, no multi-host UI in v0.1.

## Consequences
- Positive: end-to-end feedback within a week; seams discovered from
  real data, not guesswork.
- Negative: v0.1 schema and protocol will need migration later; accepted.
