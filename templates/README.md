# Mod Production Templates

Drop-in Markdown templates covering the full 6-phase Total War mod workflow and multi-agent Swarm orchestration. Copy the relevant template into your mod's design or task folder and link it to your `twkit` gates.

| Template | Lifecycle phase | Purpose | Paired tool / chapter |
|---|---|---|---|
| [`01-feasibility-study.md`](01-feasibility-study.md) | Phase 1: Feasibility | Engine hard limits, format round-trips, vanilla benchmarks, go/no-go scope | `twkit pack`, `twkit uic`, [ch.00](../docs/handbook/00-feasibility.md) |
| [`02-historical-audit.md`](02-historical-audit.md) | Phase 2: Sources & Audit | Start-year anchor rule, row-level citations, ban-lists, conflict log | `twkit source-gate`, [ch.05](../docs/handbook/05-history-and-design.md) |
| [`03-design-spec.md`](03-design-spec.md) | Phase 3: Blueprint | Factions, unit balance, scripted mechanics, 2D/3D art, and map region specs | `twkit source-gate`, [NEXT_GEN_ARCHITECTURE](../docs/NEXT_GEN_ARCHITECTURE.md) |
| [`04-work-order-brief.md`](04-work-order-brief.md) | Phase 4: Production | Bounded brief for human or AI workers (pinned SHA256 inputs, allowed files, gates) | [ch.10](../docs/handbook/10-working-with-ai-agents.md) |
| [`05-delivery-report.md`](05-delivery-report.md) | Phase 4 / 5: Handover | Worker `REPORT.md` proving determinism, gate outputs, and visual evidence | `twkit step-gate`, [ch.10](../docs/handbook/10-working-with-ai-agents.md) |
| [`06-lesson-entry.md`](06-lesson-entry.md) | Cross-cutting | Standard playbook entry (`Symptom / Root cause / Fix / How to verify / Applies to`) | [ch.01](../docs/handbook/01-lifecycle.md) |
| [`07-release-checklist.md`](07-release-checklist.md) | Phase 5 / 6: Release | Pre-release sign-off: dry-run, `pack-check`, `pins`, `ps-gate`, `workshop`, extreme boundary tests, 4-way readback | `twkit workshop`, `pack-check`, `pins`, `ps-gate`, [ch.08](../docs/handbook/08-release.md) |
| [`08-swarm-baton-spec.md`](08-swarm-baton-spec.md) | Phase 4 / 5: Swarm Overhaul | Single-Writer Map-Reduce Swarm 4-baton protocol & monotonic baseline/DLL locks for 1+ GB binary packs | `twkit workshop preflight`, [ch.02](../docs/handbook/02-campaign-map.md), [ch.10](../docs/handbook/10-working-with-ai-agents.md) |
